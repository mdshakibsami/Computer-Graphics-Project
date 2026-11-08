# How to run

## Prerequisites

- Complete `config.md` once.
- `build/AnalogClock` exists. If not, build it with the command below.

## VS Code

1. **Ctrl+Shift+B** — build.
2. **F5** — build, run and debug.

Or: **Terminal &rarr; Run Task&hellip; &rarr; run clock**.

Press any key or click the window close button to stop.

## Terminal

```bash
cd ~/MyWorkspace/Project/CG
ROOT="$HOME/.local/share/clock-bgi/root"

LD_LIBRARY_PATH="$ROOT/usr/lib/x86_64-linux-gnu" \
SDL_BGI_PALETTE=BGI \
SDL_VIDEODRIVER=x11 \
SDL_VIDEO_X11_XINPUT2=0 \
./build/AnalogClock
```

Stop with any key, the window close button, or:

```bash
pkill -x AnalogClock
```

> `SDL_VIDEODRIVER=x11` and `SDL_VIDEO_X11_XINPUT2=0` are required on this
> machine. XInput2 currently stalls SDL's window creation here.

## Build manually

```bash
cd ~/MyWorkspace/Project/CG
ROOT="$HOME/.local/share/clock-bgi/root"

mkdir -p build
g++ -std=c++17 -g -Wall -Wextra \
    -I"$ROOT/usr/include" \
    -I"$ROOT/usr/include/x86_64-linux-gnu" \
    -I"$ROOT/usr/include/SDL2" \
    AnalogClock.cpp drawing.cpp clockface.cpp -o build/AnalogClock \
    -L"$ROOT/usr/lib/x86_64-linux-gnu" \
    -lSDL_bgi -lSDL2 -lm
```

System-wide SDL_bgi:

```bash
g++ -std=c++17 AnalogClock.cpp drawing.cpp clockface.cpp \
    -o build/AnalogClock -lSDL_bgi -lSDL2 -lm
```

## Turbo C++ 3.0

1. **Project &rarr; Open Project** and create `ANALOG.PRJ`.
2. **Project &rarr; Add item** and add `AnalogClock.cpp`, `drawing.cpp` and
   `clockface.cpp`.
3. **Alt+F9** to compile, **Ctrl+F9** to run.
4. Any key stops the animation.

If the BGI path differs, edit `clock_config.h`:

```cpp
#define BGI_PATH "C:\\TURBOC3\\BGI"
```

## Expected output

A 640&times;480 white window with the project title at the top and in the
title bar, a bold black dial border, 12 dark ticks, hour numbers 1 to 12,
blue/green/red hands, and a digital `HH:MM:SS` readout, refreshed once per
second.

## Troubleshooting

| Problem | Fix |
|---|---|
| `libSDL2_bgi.so` not found | set `LD_LIBRARY_PATH="$ROOT/usr/lib/x86_64-linux-gnu"` |
| `graphics.h: No such file` | check the `-I` paths or rerun `config.md` |
| `cannot find -lSDL_bgi` | check the `-L` path |
| Window never appears / hangs | use `SDL_VIDEODRIVER=x11 SDL_VIDEO_X11_XINPUT2=0` |
| `GLib-GIO-ERROR ... 'antialiasing'` | same: X11 avoids GTK/libdecor |
| Key press does not exit | click the window first, or `pkill -x AnalogClock` |
| `debug adapter process has failed` | install `gdb`, or use the run task instead of F5 |
