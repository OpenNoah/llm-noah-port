/* Guest helper: dumps a font's outlines through the FreeType it is linked with (the vendor
 * libfreetype.so.6.3.8 opens the Hifont MiniType .mtf fonts).
 * usage: mtfdump <font> <pixel size> [first-gid count]
 * Coordinates and advances are 26.6 at that pixel size, unhinted (the MiniType driver returns
 * zero outlines and metrics with FT_LOAD_NO_SCALE).
 * Notes and status: docs/hifont-mtf.md.
 * Output (text):
 *   S <ascender> <descender> <height> <max_advance>   (size metrics, 26.6)
 *   F <num_glyphs> <units_per_EM> <ascender> <descender> <height> <face_flags> <family>|<style>
 *   M <index> <platform_id> <encoding_id>     (each charmap)
 *   C <char code> <gid>                       (Unicode charmap; with a gid range, only when
 *                                              it starts at 0)
 *   G <gid> <format> <advance.x> <lsb> <n_contours> <n_points> [<end>...]  then
 *   B <gid> <format> <advance.x> <left> <top> <width> <rows> <pitch> <pixel_mode>  (no outline)
 *   P <x> <y> <tag> ...                       (all points of the glyph on one line;
 *                                              tag 1 = on curve, 0 = conic, 2 = cubic)
 *   E <gid> <error without bitmaps> <error with bitmaps>
 */
#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_OUTLINE_H
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    FT_Library lib;
    FT_Face face;
    FT_UInt gid;
    FT_ULong c;
    long first = 0, count = -1, g;
    int e, i;
    if (argc < 2)
        return 2;
    if (argc < 3)
        return 2;
    if (argc > 4) {
        first = atol(argv[3]);
        count = atol(argv[4]);
    }
    if ((e = FT_Init_FreeType(&lib)) || (e = FT_New_Face(lib, argv[1], 0, &face))) {
        fprintf(stderr, "error %d\n", e);
        return 1;
    }
    if ((e = FT_Set_Pixel_Sizes(face, 0, atoi(argv[2])))) {
        fprintf(stderr, "size error %d\n", e);
        return 1;
    }
    printf("S %ld %ld %ld %ld\n", face->size->metrics.ascender, face->size->metrics.descender,
           face->size->metrics.height, face->size->metrics.max_advance);
    printf("F %ld %d %d %d %d %ld %s|%s\n", face->num_glyphs, face->units_per_EM, face->ascender,
           face->descender, face->height, face->face_flags,
           face->family_name ? face->family_name : "", face->style_name ? face->style_name : "");
    for (i = 0; i < face->num_charmaps; i++)
        printf("M %d %d %d\n", i, face->charmaps[i]->platform_id, face->charmaps[i]->encoding_id);
    if (count < 0 || first == 0) {
        if (FT_Select_Charmap(face, FT_ENCODING_UNICODE) == 0) {
            c = FT_Get_First_Char(face, &gid);
            while (gid) {
                printf("C %lu %u\n", c, gid);
                c = FT_Get_Next_Char(face, c, &gid);
            }
        }
    }
    for (g = first; g < face->num_glyphs && (count < 0 || g < first + count); g++) {
        FT_Outline *o;
        e = FT_Load_Glyph(face, (FT_UInt)g, FT_LOAD_NO_HINTING | FT_LOAD_NO_BITMAP);
        if (e) {
            int e2 = FT_Load_Glyph(face, (FT_UInt)g, FT_LOAD_NO_HINTING);
            if (e2)
                printf("E %ld %d %d\n", g, e, e2);
            else
                printf("B %ld %lx %ld %d %d %d %d %d %d\n", g, (unsigned long)face->glyph->format,
                       face->glyph->advance.x, face->glyph->bitmap_left, face->glyph->bitmap_top,
                       face->glyph->bitmap.width, face->glyph->bitmap.rows, face->glyph->bitmap.pitch,
                       face->glyph->bitmap.pixel_mode);
            continue;
        }
        o = &face->glyph->outline;
        printf("G %ld %lx %ld %ld %d %d", g, (unsigned long)face->glyph->format,
               face->glyph->advance.x, face->glyph->metrics.horiBearingX,
               o->n_contours, o->n_points);
        for (i = 0; i < o->n_contours; i++)
            printf(" %d", o->contours[i]);
        printf("\nP");
        for (i = 0; i < o->n_points; i++)
            printf(" %ld %ld %d", o->points[i].x, o->points[i].y, o->tags[i] & 3);
        printf("\n");
    }
    return 0;
}
