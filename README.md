# noah-port

Qt 6 ports of the applications of the NP1501 (a Chinese e-book reader that ran Qtopia/Opie
on Qt/Embedded 2.3), built from the reverse-engineered NP1501 sources and checked
against the real device.

The apps are **SciCal**, the calculator, **rmanager** (资源管理), the file manager, and **VLE**
(电学实验室), the electricity lab (work in progress, see "VLE" below).
The repository is laid out so that later ports can reuse everything: the libraries in
`libs/` and the scripts that import the vendor firmware's files into `assets/`.

```
apps/scical        the calculator (simple and scientific pages)
  core/            the vendor's calculator logic, verbatim (libscical.so)
apps/rmanager      the resource (file) manager
apps/vle           the electricity lab: circuit editor and simulator
libs/sciparser     the vendor's expression parser, verbatim
libs/madplayer     MP3 key-click sounds on QtMultimedia
libs/noahqpe       the Qt/Embedded 2.3 + Qtopia pieces the apps need, as Qt 6
assets/            not in the repository: the firmware files, see "Vendor files" below
  QtPalmtop/       pictures, help, themes (firmware /mnt/ProgFS/QtPalmtop)
  Data/            sounds (firmware /mnt/Data)
  fonts/           the device bitmap fonts, converted (see "Fonts")
scripts            import-assets.py (+ assets.txt), convert-fonts.py, build-hfsong.py
                   (guest/: the device-side capture tool)
tests              QtTest suites (ctest)
docs               notes (hifont-mtf.md: the HF_Song/HF_ZhiHei MTF fonts;
                   windows-deploy.md: packaging for Windows)
```

## Vendor files

The pictures, translations, help, themes, sounds and fonts belong to the vendor and are
not committed. Import them from an extracted NP1501 firmware root filesystem (the tree
containing `mnt/ProgFS` and `mnt/Data`):

```sh
python3 scripts/import-assets.py <rootfs> [--hf-fonts <dir>] [--hfsong-dump <glyphdump output>]
```

It copies the files listed in `scripts/assets.txt` into `assets/` and converts the fonts
(see "Fonts"; needs `fonttosfnt` and Python fontTools, plus PIL for `--hfsong-dump`).
HF_Song and HF_ZhiHei need converting to TrueType first (`docs/hifont-mtf.md`);
`--hf-fonts` copies `HF_Song.ttf` / `HF_ZhiHei.ttf` from a directory. Without them HF_Song
uses a device glyph capture if given, else the host Song font. CMake warns when the asset
trees are missing.

## Building

```sh
python3 scripts/import-assets.py <rootfs>
cmake -S . -B build -DCMAKE_PREFIX_PATH=/opt/Qt/6.12.1/gcc_64
cmake --build build -j
ctest --test-dir build
build/apps/scical/SciCal
build/apps/rmanager/rmanager
```

Qt 6.2 or newer (Core, Gui, Widgets; Multimedia for the sounds). CMake 3.21 or newer.
`NOAH_BUILD_TESTS=ON` by default. `NOAH_QPE_DIR`, `NOAH_DATA_DIR` and `NOAH_FONT_DIR`
give the build-time defaults for the asset trees; an install puts the assets under
`<prefix>/share/noah`.

## Run-time files

The apps find the firmware trees the same way the device does (`Noah::qpeDir()`,
`dataDir()`, `fontDir()`, `settingsDir()` in `libs/noahqpe/src/noahpaths.cpp`). Each can be
pointed elsewhere with an environment variable:

| variable | what | default |
| --- | --- | --- |
| `QPEDIR`, `OPIEDIR` | QtPalmtop tree (pictures, help, themes) | `assets/QtPalmtop` |
| `NOAH_DATA_DIR` | sounds | `assets/Data` |
| `NOAH_FONT_DIR` | the device bitmap fonts | `assets/fonts` |
| `NOAH_SETTINGS_DIR` | settings (the simple page's speaker file, `Filebrowser.conf`) | `~/.config/noah/Settings` |
| `NOAH_FONT_FAMILY` | host fallback for the device's "noah" fonts | `Helvetica` |
| `NOAH_SONG_FONT_FAMILY` | fallback for HF_Song | `Noto Serif CJK SC` |
| `NOAH_SCALE`, `--scale N` | `QT_SCALE_FACTOR` | off |
| `LANG` (`LC_ALL`, `LC_MESSAGES`) | language of the translations (`zh_CN` as on the device) | the system's |

The same variables (and any other, e.g. Qt's) can be given in a `noah.env` file of
`KEY=VALUE` lines, read before Qt starts (`libs/noahqpe/src/noahenv.cpp`): next to the
executable, then `<user config dir>/noah/noah.env` (`~/.config/noah`, `%LOCALAPPDATA%\noah`),
then `$NOAH_ENV_FILE`; the environment overrides the files. `noah.env.example` (installed next
to the executables) lists the common ones. The locale variables work on Windows too (Qt only
reads them on Unix): they set Qt's default locale, from which the apps pick their
translations. Without a Chinese locale the apps show their source strings, which are English.

Logs: `QT_LOGGING_RULES="noah.fonts.debug=true"` shows how each font was matched;
`scical.debug` traces the calculator's key handlers.

## Fonts

The device draws its text with bitmap fonts: the "noah" BDF fonts (12/16/24 px, regular/
bold/italic, ISAS character set, public domain) and the scalable HF_Song / HF_ZhiHei
MiniType fonts. `Noah::deviceFont(family, size, weight, italic)` (`noahfonts.cpp`) repeats
Qt/Embedded 2.3's matching (`QFontManager::cmpFontDef`) over the device's fontdir, so
`deviceFont("Helvetica", 32, 75)` picks the same font the device did.

The fonts are bitmap-only OpenType files (`.otb`, an sfnt holding only bitmap strikes):
FreeType reads their glyphs on demand, about six times faster to load than the PCF files
used before, and draws them pixel for pixel.

- **noah** matches use the real device glyphs, converted with `scripts/convert-fonts.py`
  (BDF → `.otb` with `fonttosfnt`, Qt 2 metrics; one family per size, `No12`/`No16`/`No24`).
  `import-assets.py` runs it; on its own:

  ```sh
  python3 scripts/convert-fonts.py <rootfs>/mnt/ProgFS/qt-2.3.10/lib/fonts assets/fonts
  ```

  (`fonttosfnt` from xfonts-utils and Python fontTools must be installed.)
- **HF_Song / HF_ZhiHei** are Hifont MiniType fonts only the vendor's FreeType can open.
  Converted to TrueType (`HF_Song.ttf`, `HF_ZhiHei.ttf` in `assets/fonts`, see
  `docs/hifont-mtf.md`) they are drawn as scalable fonts with Qt's rendering: anti-aliased,
  unhinted, fractional advances. The shapes are the device's; text is slightly wider than on
  the device (it truncates each advance to whole pixels: `1234567890` at 32 px is 5 px
  wider) and stays sharp on scaled screens. Fidelity is traded for sharpness here on
  purpose.
- **Fallback for HF_Song without the TrueType file:** its glyphs
  at the sizes the apps use (32 px: SciCal's simple display) can be captured on the device:
  `scripts/guest/glyphdump.cpp` (cross-built against the vendor `libqte`, run on the VM
  with the vendor `qt-2.3.10/lib/libfreetype.so.6.3.8` preloaded) prints each glyph's
  anti-aliased coverage, and `scripts/build-hfsong.py <dump> assets/fonts/hfsong_32.otb`
  (or `import-assets.py --hfsong-dump <dump>`) turns that into a colour bitmap strike (CBDT; Qt's FreeType engine draws grayscale EBDT
  strikes wrongly), family `HFSong32`, drawn black. The strike stores each device pixel as
  2×2 pixels and is drawn at half size: Qt mis-scales colour strikes drawn at exactly their
  own size on high-DPI screens (they came out too small), and halving is still exact.
  Without a capture, other sizes and characters, and
  **simsun**, fall back to `NOAH_SONG_FONT_FAMILY` (a serif CJK font), **HF_ZhiHei** to
  `NOAH_FONT_FAMILY`, at the exact pixel size.

## Fidelity

The port is a line-by-line port of the reverse-engineered `NK2*` classes and of the Qt 2
and Opie code they call (the Qt 2.3.10 and Opie sources of the reverse-engineering tree). Where the
vendor had a bug, the port keeps it (the tests document them, e.g. the scientific page's
memory keys do nothing, `CE` keeps the formula).

Screenshots of the port (Xvfb, 320×240) compared with the device's own screens are
pixel-identical for: the simple page (display included, with the captured HF_Song glyphs), the empty and filled scientific pages, the base and
angle menus, every number base, the syntax-error dialog and the state after it, and the
help window.

Known differences:

- The simple display shows HF_Song glyphs captured at 32 px (ASCII and the CJK characters
  of the calculator's messages); any other character comes from the host Song face. The
  captured glyphs are colour glyphs, so they stay black when selected.
- `NK2LineEdit` sets text margins so that Qt 6 places the text where Qt 2's QLineEdit did
  (Qt 2 computed the baseline as (height + font height) / 2 - descent - 1 and kept 2 px
  on each side; Qt 6 centres the line and keeps 4 px on the right).
- `NMMessageBox`'s error dialog is parented to the calculator page (Qt 2 parented it to the
  application).
- `NK2Calculator::closeEvent` checks the page pointers for null; the vendor does not (it
  crashes when a page was never created).
- Sounds are read from `NOAH_DATA_DIR/calc/` (the device's `/mnt/Data/calc`), settings from
  `NOAH_SETTINGS_DIR` (the device's `/Settings`).

### rmanager

Checked against the vendor app running on the NP1501 VM (framebuffer grabbed over VNC):
the root view (我的磁盘, the 本地磁盘 row with total/available size, the 文件名 / 大小 /
可用大小 header with its sort arrow, the seven title-bar buttons, "?" and close) and the
directory view match. The logic follows the reverse-engineered `NMFileView` /
`NMFileBrowser`; the deviations are:

- The storage root (the vendor's `/mnt`) lists one disk, 本地磁盘, which is `/` on Linux (the
  vendor's `/mnt/UsrDisk`; elsewhere the home directory); there is no SD card (`/mnt/mmc`). ".." from the disk's top goes to
  the root; searching at the root searches the disk.
- File operations use QFile/QDir instead of the vendor's `/bin/rm -rf`, `/bin/cp -fpR` and
  `/bin/mv -f` (same results, including replacing and moving across file systems); ".."
  is never removed. Searching walks the tree instead of running `find -name "*key*"`, with
  the same case-insensitive glob.
- The list refreshes through `QFileSystemWatcher` (the vendor: dnotify + SIGRTMIN+1).
- Opening a file reads the `.desktop` link that `apps/resourcemanager.app` `[MineType]`
  names and starts its `Exec=` program (looked up next to rmanager, in the build tree, in
  `$QPEDIR/bin`, then on `PATH`) with the file as the argument. The vendor's package
  handlers (`_tnm_p`, `ipk`, `unipk`) are not ported.
- The dialogs' line edits get a white field with a thin border (on the device they sit on
  the background picture without a frame).

### VLE

The editor (`build/apps/vle/VLE [file.vle]`) with the simulator, checked against the vendor
app in the VM: the editor window, the title-bar menus, the parts box and its popups, and
the attribute dialogs (resistor, cell, lamp, meters, fuse, relay, coil and magnet, motor,
black box, password), the program and variable editors, the curve windows and the note
editor. A circuit file (`.vle`) opens, solves and draws the same as the vendor's
(`vle_probe file.vle out.png`). Not ported yet: the welcome window, the `.nwf` Flash help,
the loop-mounted courseware and the instructions window. Open and save use rmanager's file
browser (`NMFileBrowser`, open and save modes).

- Records of the simulator keep the device's layout (32-bit words); strings in them are
  4-byte handles into a pool (`str32.h`).
- Experiments are kept in `$HOME/学习/理化实验室/电学实验室/`; settings in
  `NOAH_SETTINGS_DIR/VLE/`.
- `vle_dialogs outdir` shows every attribute dialog on empty data and writes PNGs;
  `tst_vle` is the smoke test.
