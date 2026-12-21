# Windows deployment: extra steps

What a Windows package of the ports needs beyond building the executables. The build
itself is the usual CMake build with a Windows Qt 6 kit; the steps below are about the
run-time files the apps look for. Not verified on Windows (the Windows-only code was only
compile-checked); the Linux behaviour of the same code paths was tested.

## Layout

The apps find their files relative to the executable (`Noah::qpeDir()`, `fontDir()` in
`libs/noahqpe/src/noahpaths.cpp`):

```
<package>\
  bin\
    SciCal.exe, rmanager.exe, VLE.exe
    Qt and FFmpeg DLLs (windeployqt), vc_redist.x64.exe
    noah.env                      settings, see below
  share\noah\
    QtPalmtop\                    pictures, help, themes, translations (assets/QtPalmtop)
    Data\                         sounds (assets/Data)
    fonts\                        the converted device fonts (assets/fonts)
```

`cmake --install build --prefix <package>` produces this (the executables, `bin\noah.env.example`
and `share\noah\` from `assets/`); then run `windeployqt` on each executable in `bin\` for the
Qt DLLs and plugins (Multimedia brings the FFmpeg DLLs). Ship `vc_redist.x64.exe` (MSVC
builds) or install the redistributable on the target.

## Fonts

- The fonts directory must hold the `.otb` files from `scripts/convert-fonts.py`
  (`noah_12/16/24[_B|_I].otb`), **not** the old `.pcf.gz` files: the apps only load
  `noah_*.otb`, `HF_*.ttf` and `hfsong_*.otb`. Without them they fall back to host fonts
  (wrong sizes and look).
- Rebuild the `.otb` files whenever `convert-fonts.py` changes. The current version adds
  empty zero-width glyphs (U+200B etc.); the help browser relies on them for its line
  breaking, and with older `.otb` files help text lines come out too tall.
- Optional: `HF_Song.ttf` and `HF_ZhiHei.ttf` (the converted MiniType fonts,
  `import-assets.py --hf-fonts DIR`) for SciCal's large display font; else `hfsong_32.otb`
  (glyph capture), else a host Song font.
- The bitmap-only `.otb` fonts need Qt's FreeType font engine; DirectWrite silently ignores
  them. The apps select it themselves (`QT_QPA_PLATFORM=windows:fontengine=freetype`)
  unless `QT_QPA_PLATFORM` is already set. If you set `QT_QPA_PLATFORM` (environment or
  `noah.env`), keep `fontengine=freetype` in it.

## Settings: `noah.env`

Environment variables are awkward for double-clicked executables, so the apps read
`KEY=VALUE` lines from `noah.env` before Qt starts (`libs/noahqpe/src/noahenv.cpp`):

1. `bin\noah.env`, next to the executable;
2. `%LOCALAPPDATA%\noah\noah.env` (per user);
3. the file named by `NOAH_ENV_FILE`.

Later files override earlier ones, and real environment variables override both. Copy
`bin\noah.env.example` to `bin\noah.env`. The minimum is:

```
LANG=zh_CN.utf8
```

Without it Windows' own language is used: the apps then show their untranslated source
strings (English) unless Windows runs in Chinese. Qt ignores `LANG` on Windows; the apps
apply `LC_ALL` / `LC_MESSAGES` / `LANG` themselves. Other useful keys: `NOAH_SCALE=2` (integer
UI scale, same as `--scale 2`), and `QPEDIR`, `NOAH_DATA_DIR`, `NOAH_FONT_DIR`, `NOAH_SETTINGS_DIR`
for files outside the standard layout. Notepad's UTF-8 BOM is accepted. Each app writes
`noahqpe: settings from <file>` to its log when it reads a file.

## Assets to refresh in an existing package

When updating an older package, copy `assets/` again rather than only the executables.
Recent additions:

- `QtPalmtop\help\zh_CN\html\`: `rmanager.html`, `DirectoryCreate.html`, `FileRename.html`,
  `FileSearch.html`, `SearchResult.html` (rmanager's help is blank without them);
- `QtPalmtop\apps\6Tools\00rmanager.desktop` (the vendor's location);
- `fonts\`: the rebuilt `.otb` files (above) and optionally the `HF_*.ttf` fonts.

## Run-time behaviour on Windows

- rmanager's 本地磁盘 is the user's home directory (`%USERPROFILE%`); there is no SD card.
- Settings (SciCal's speaker state, rmanager's `Filebrowser.conf`) go to
  `%LOCALAPPDATA%\noah\Settings` unless `NOAH_SETTINGS_DIR` is set.
- Opening a file from rmanager uses the vendor association table
  (`QtPalmtop\apps\resourcemanager.app`) and starts the associated port by name; types
  without a ported application report "此文件在此不能打开!".
- VLE keeps experiments in `%USERPROFILE%\学习\理化实验室\电学实验室\` (created on start) and its
  settings in `<settings>\VLE\`. It needs `QtPalmtop\pics\np1000\VLE` and `...\nk2pub` from
  `assets/` (the `scripts/assets.txt` manifest lists them).
