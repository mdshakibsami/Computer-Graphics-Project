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
SDL_VIDEODRIVER=wayland \
GDK_BACKEND=wayland \
./build/AnalogClock
```

Stop with any key, the window close button, or:

```bash
pkill -x AnalogClock
```

> `SDL_VIDEODRIVER=wayland` and `GDK_BACKEND=wayland` are required on this
> machine. Omit both on an X11-only system.

## Build manually

```bash
cd ~/MyWorkspace/Project/CG
ROOT="$HOME/.local/share/clock-bgi/root"

mkdir -p build
g++ -std=c++17 -g -Wall -Wextra \
    -I"$ROOT/usr/include" \
    -I"$ROOT/usr/include/x86_64-linux-gnu" \
    -I"$ROOT/usr/include/SDL2" \
    AnalogClock.cpp -o build/AnalogClock \
    -L"$ROOT/usr/lib/x86_64-linux-gnu" \
    -lSDL_bgi -lSDL2 -lm
```

System-wide SDL_bgi:

```bash
g++ -std=c++17 AnalogClock.cpp -o build/AnalogClock -lSDL_bgi -lSDL2 -lm
```

## Turbo C++ 3.0

1. Open `AnalogClock.cpp` in Turbo C++.
2. **Alt+F9** to compile, **Ctrl+F9** to run.
3. Any key stops the animation.

If the BGI path differs, edit the top of `AnalogClock.cpp`:

```cpp
#define BGI_PATH "C:\\TURBOC3\\BGI"
```

## Expected output

A 640&times;480 black window with a white dial, 12 cyan ticks, red/green/yellow
hands, and a digital `HH:MM:SS` readout, refreshed once per second.

## Troubleshooting

| Problem | Fix |
|---|---|
| `libSDL2_bgi.so` not found | set `LD_LIBRARY_PATH="$ROOT/usr/lib/x86_64-linux-gnu"` |
| `graphics.h: No such file` | check the `-I` paths or rerun `config.md` |
| `cannot find -lSDL_bgi` | check the `-L` path |
| Window never appears / hangs | use `SDL_VIDEODRIVER=wayland` (or `x11` on X11-only systems) |
| `GLib-GIO-ERROR ... 'antialiasing'` | use `GDK_BACKEND=wayland` (GTK3/libdecor X11 issue) |
| Key press does not exit | click the window first, or `pkill -x AnalogClock` |
| `debug adapter process has failed` | install `gdb`, or use the run task instead of F5 |
