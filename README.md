qimgv | Current version: 1.0.3
=====
Image viewer with optional video support. Fork of [easymodo/qimgv](https://github.com/easymodo/qimgv) with an improved volume control and a few extra settings.

## Screenshots

Main window & panel        |  Folder view   |  Settings window  
:-------------------------:|:-------------------------:|:-------------------------:|
[![img1](qimgv/distrib/screenshots/qimgv0.9_1_thumb.jpg)](qimgv/distrib/screenshots/qimgv0.9_1.jpg?raw=true)  |  [![img2](qimgv/distrib/screenshots/qimgv0.9_2_thumb.jpg)](qimgv/distrib/screenshots/qimgv0.9_2.jpg?raw=true) | [![img3](qimgv/distrib/screenshots/qimgv_3_thumb.jpg)](qimgv/distrib/screenshots/qimgv_3.jpg?raw=true)

## Features

- Fully configurable, including themes and shortcuts
- High quality scaling
- Basic image editing: crop, rotate, resize
- Quick copy / move of images to different folders
- Video playback via libmpv, with a volume control that goes up to 150%
- Folder view mode
- Run shell scripts on the current image
- Extra image formats through plugins (JPEG-XL, AVIF, APNG, HEIF, RAW)

## What's new in this fork

### Volume control

While a video is playing, the control bar has a full volume control next to the mute button:

`[mute] [-] [ slider with % ] [+]`

- The **slider** shows the current volume as a percentage inside the bar. Click or drag to set it.
- The **-** and **+** buttons change the volume by 5%. Hold a button to repeat. They are disabled at 0% and 150%.
- Volume can be **boosted up to 150%**. Everything above 100% is shown in red.
- Scrolling the mouse wheel over the volume slider does nothing, so it can't be changed by accident.
- Moving the slider unmutes the video.
- A small volume indicator also appears at the top of the window when the volume is changed with the `volumeUp` / `volumeDown` actions. These have no default shortcut; assign them in __Settings > Controls__.
- __Settings > General > Video playback > Remember volume__ (on by default): restore the last volume on startup. Turn it off to always start at 100%.

### Right-click menu

Both options are in __Settings > General > User interface__ and apply the next time the menu is opened:

- __Show print option__ (on by default): turn it off to remove Print from the right-click menu. The print shortcut (Ctrl+P) is disabled as well.
- __Show button names on hover in the right-click menu__ (on by default): hovering over the icon-only buttons (zoom, fit, rotate, flip, crop, resize) shows their name and shortcut.

### Build and packaging

- The Windows package is built automatically by GitHub Actions and works with current MSYS2 (see [Installation](#installation)).
- The version is defined in one place, `project(VERSION ...)` in `CMakeLists.txt`.
- Exif support builds against exiv2 0.28 as well as older versions.

## Default control scheme

| Action  | Shortcut |
| ------------- | ------------- |
| Next image  | Right arrow / MouseWheel |
| Previous image  | Left arrow / MouseWheel |
| Goto first image  | Home |
| Goto last image  | End |
| Zoom in  | Ctrl+MouseWheel / Ctrl+Up |
| Zoom out  | Ctrl+MouseWheel / Ctrl+Down |
| Zoom (alt. method) | Hold right mouse button & move up / down |
| Fit mode: window | 1 |
| Fit mode: width | 2 |
| Fit mode: 1:1 (no scaling) | 3 |
| Switch fit modes  | Space |
| Toggle fullscreen mode  | DoubleClick / F / F11 |
| Exit fullscreen mode | Esc |
| Show EXIF panel  | I |
| Crop image  | X |
| Resize image  | R |
| Rotate left  | Ctrl+L |
| Rotate Right  | Ctrl+R |
| Open containing directory | Ctrl+D |
| Slideshow mode | ~ |
| Shuffle mode | Ctrl+~ |
| Quick copy  | C |
| Quick move  | M |
| Move to trash | Delete |
| Delete file  | Shift+Delete |
| Save  | Ctrl+S |
| Save As  | Ctrl+Shift+S |
| Folder view | Enter / Backspace |
| Open | Ctrl+O |
| Print / Export PDF | Ctrl+P (can be disabled, see above) |
| Settings  | P |
| Exit application | Esc / Ctrl+Q / Alt+X / MiddleClick |

... and more. Every shortcut can be changed in __Settings > Controls__.

## User interface

The UI is kept uncluttered: elements show up only when you need them. There is a pull-down panel with thumbnails, a folder view, and a context menu on right click.

### Quick copy / quick move

Bring up the panel with the C or M shortcut. It shows 9 destination directories; click the folder icon to change them. With the panel visible, press 1 - 9 to copy / move the current image to the matching directory. Press C or M again to hide the panel.

### Running scripts

You can run custom scripts on the current image. Open __Settings > Scripts__ and press Add. You can use a shell command or a shell script.

Example of a command:

`convert %file% %file%_.pdf`

Example of a shell script file (`$1` is the image path):
```
#!/bin/bash
gimp "$1"
```
_The script file must be executable and start with a "shebang" (`#!/bin/bash`)._

Then go to __Settings > Controls > Add__, select the script and assign a shortcut like for any other action.

### HiDPI (Linux / macOS only)

If qimgv looks too small or too big, override the scale factor:
```
QT_SCALE_FACTOR="1.5" qimgv /path/to/image.png
```
You can put this in the `qimgv.desktop` file to make it permanent. Values below `1.0` are not supported. qimgv also follows the global scale factor set in KDE's system settings.

### High quality scaling

Better scaling filters are available when built with `opencv` support (on by default). Choose one in __Settings > View__; `Bicubic` or `Bilinear+sharpen` is recommended.

## Additional image formats

qimgv can open some extra formats through third-party Qt image plugins. All of them are included in the Windows package.

| Format  | Plugin |
| ------- | ------------- |
| JPEG-XL | [novomesk/qt-jpegxl-image-plugin](https://github.com/novomesk/qt-jpegxl-image-plugin) |
| AVIF | [novomesk/qt-avif-image-plugin](https://github.com/novomesk/qt-avif-image-plugin) |
| APNG | [Skycoder42/QtApng](https://github.com/Skycoder42/QtApng) |
| HEIF / HEIC | [jakar/qt-heif-image-plugin](https://github.com/jakar/qt-heif-image-plugin) |
| RAW | [mardy/qtraw](https://gitlab.com/mardy/qtraw) |

## Installation

### Windows

Download the latest `qimgv-x64_*.7z` from the [releases page](https://github.com/WitherOfMc/qimgv/releases) (the `latest-dev` pre-release) and extract it anywhere. The build is portable and includes video support: everything stays in the extracted folder.

The package is built by the __msys2 dev-latest__ GitHub Actions workflow (`.github/workflows/build-package.yml`, using `scripts/build-qimgv.sh`). It runs on every push to `master` and can also be started by hand from the Actions tab.

### Linux and other systems

There is no prebuilt package for this fork, so build it from source:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

You need Qt 5.12+ or Qt 6 (Core, Widgets, Svg, PrintSupport; Qt 6 also needs OpenGLWidgets) and exiv2. Optional features are controlled with CMake options:

| Option | Default | Description |
| ------ | ------- | ----------- |
| `VIDEO_SUPPORT` | ON | Video playback (needs libmpv) |
| `OPENCV_SUPPORT` | ON | High quality scaling (needs OpenCV) |
| `EXIV2` | ON | Read / write exif tags |
| `KDE_SUPPORT` | OFF | Background blur on KDE |
| `USE_QT5` | ON | Prefer Qt 5 if both Qt versions are installed |

Example: `cmake -S . -B build -DVIDEO_SUPPORT=OFF`

More details on dependencies are in the upstream wiki: [Compiling qimgv from source](https://github.com/easymodo/qimgv/wiki/Compiling-qimgv-from-source).

## Credits

qimgv is written by [easymodo](https://github.com/easymodo) and contributors, and is licensed under the GPL (see `LICENSE`).
