# noah-port

Qt 6 ports of the applications of the NP1501 (a Chinese e-book reader that ran Qtopia/Opie
on Qt/Embedded 2.3), built from the reverse-engineered NP1501 sources and checked
against the real device.

The apps are **SciCal**, the calculator, and **rmanager** (资源管理), the file manager.
The repository is laid out so that later ports can reuse everything: the libraries in
`libs/` and the assets copied from the vendor firmware in `assets/`.

```
apps/scical        the calculator (simple and scientific pages)
  core/            the vendor's calculator logic, verbatim (libscical.so)
apps/rmanager      the resource (file) manager
libs/sciparser     the vendor's expression parser, verbatim
libs/madplayer     MP3 key-click sounds on QtMultimedia
libs/noahqpe       the Qt/Embedded 2.3 + Qtopia pieces the apps need, as Qt 6
assets/QtPalmtop   pictures, help, themes (firmware /mnt/ProgFS/QtPalmtop)
assets/Data        sounds (firmware /mnt/Data)
assets/fonts       the device bitmap fonts, converted (see below)
scripts            convert-fonts.py
tests              QtTest suites (ctest)
```

## Building

```sh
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

Logs: `QT_LOGGING_RULES="noah.fonts.debug=true"` shows how each font was matched;
`scical.debug` traces the calculator's key handlers.

## Fonts

The device draws its text with bitmap fonts: the "noah" BDF fonts (12/16/24 px, regular/
bold/italic, ISAS character set, public domain) and the scalable HF_Song / HF_ZhiHei
MiniType fonts. `Noah::deviceFont(family, size, weight, italic)` (`noahfonts.cpp`) repeats
Qt/Embedded 2.3's matching (`QFontManager::cmpFontDef`) over the device's fontdir, so
`deviceFont("Helvetica", 32, 75)` picks the same font the device did.

- **noah** matches use the real device glyphs, converted with `scripts/convert-fonts.py`
  (BDF → PCF.gz, Qt 2 metrics). Regenerate them with:

  ```sh
  python3 scripts/convert-fonts.py <firmware>/mnt/ProgFS/qt-2.3.10/lib/fonts assets/fonts
  ```

  (`bdftopcf` and `gzip` must be installed; run `bdftopcf` without `-t`.)
- **HF_Song / simsun** matches fall back to `NOAH_SONG_FONT_FAMILY` (a serif CJK font),
  **HF_ZhiHei** to `NOAH_FONT_FAMILY`, at the exact pixel size.

## Fidelity

The port is a line-by-line port of the reverse-engineered `NK2*` classes and of the Qt 2
and Opie code they call (the Qt 2.3.10 and Opie sources of the reverse-engineering tree). Where the
vendor had a bug, the port keeps it (the tests document them, e.g. the scientific page's
memory keys do nothing, `CE` keeps the formula).

Screenshots of the port (Xvfb, 320×240) compared with the device's own screens are
pixel-identical for: the simple page, the empty and filled scientific pages, the base and
angle menus, every number base, the syntax-error dialog and the state after it, and the
help window.

Known differences:

- The simple display's digits use HF_Song, whose glyphs are not in the firmware (they come
  from the vendor's MiniType files, which the port cannot render); a serif CJK fallback is
  used, so those digits differ by a few pixels (293 px of the simple page).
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

- The storage root (the vendor's `/mnt`) lists one disk, 本地磁盘, which is `$HOME` (the
  vendor's `/mnt/UsrDisk`); there is no SD card (`/mnt/mmc`). Paths outside `$HOME` show
  `$HOME`; ".." from `$HOME` goes to the root; searching at the root searches `$HOME`.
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
