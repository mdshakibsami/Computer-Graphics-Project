# Analog Clock Project

**Computer Graphics course project** — an **interactive analog clock** written
in C++ against the BGI `graphics.h` API.

The project deliberately avoids BGI's built-in `line()` and `circle()` functions:
the dial, the twelve hour ticks and all three hands are rasterised pixel by pixel
with `putpixel()`.

![Analog clock screenshot](screenshot.png)

## Algorithms

| Drawing step | Algorithm |
|---|---|
| Hands and hour ticks | Bresenham's integer line algorithm (`drawBresenhamLine`) |
| Clock dial | Midpoint circle algorithm with 8-way symmetry (`drawMidpointCircle`) |
| Tick / hand placement | Polar to Cartesian mapping, 0&deg; = 12 o'clock, clockwise |
| Animation | `time()` / `localtime()`, one frame per second, `cleardevice()` each frame |

## Features

- Project title displayed at the top and in the SDL window title bar
- Centre `(320, 240)`, radius `170`, designed for a 640&times;480 canvas
- White background with a bold 4-pixel black dial border and hour numbers 1 to 12
- 12 dark 2-pixel ticks; 12, 3, 6 and 9 are longer
- Blue hour hand (shortest), green minute hand (medium), red second hand (longest)
- Digital `HH:MM:SS` readout below the dial via `outtextxy()`
- Any key exits, and the window close button also ends the program cleanly

## Files

| File | Purpose |
|---|---|
| `AnalogClock.cpp` | Program entry point, BGI/SDL setup and the main loop |
| `clock_config.h` | Project title, clock geometry, colours and BGI path |
| `drawing.h` / `drawing.cpp` | Bresenham line, midpoint circle and thick border |
| `clockface.h` / `clockface.cpp` | Title, ticks, hour numbers, hands and digital time |
| `config.md` | One-time setup (sandboxed SDL_bgi, system install, Turbo C++) |
| `run.md` | How to build and run, plus troubleshooting |
| `.vscode/` | Ready-made VS Code build / debug tasks |

## Quick start (already-configured Linux machine)

```bash
cd ~/MyWorkspace/Project/CG
LD_LIBRARY_PATH="$HOME/.local/share/clock-bgi/root/usr/lib/x86_64-linux-gnu" \
SDL_VIDEODRIVER=x11 \
SDL_VIDEO_X11_XINPUT2=0 \
  ./build/AnalogClock
```

Or in VS Code: **Ctrl+Shift+B** to build, **F5** to run.

## Turbo C++ 3.0

The entry point keeps the original Turbo C++ path behind `#ifdef _SDL_BGI_H`
guards, so the same modules still compile with BGI in DOSBox. Add
`AnalogClock.cpp`, `drawing.cpp` and `clockface.cpp` to a Turbo C++ project, and
set `BGI_PATH` in `clock_config.h` if your installation is not `C:\TURBOC3\BGI`.

See `config.md` and `run.md` for details.
