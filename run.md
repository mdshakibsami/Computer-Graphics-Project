# How to run

## Prerequisites

Complete the setup in `config.md` first. The short version for this machine:

- Linux, `g++`
- private SDL_bgi SDK in `$HOME/.local/share/clock-bgi/root`
- program already built at `build/AnalogClock`

If `build/AnalogClock` does not exist, build it first (see below).

---

## 1. Run from VS Code (recommended)

1. Open the project folder:

   ```bash
   code ~/MyWorkspace/Project/CG
   ```

2. Install the **C/C++** extension if VS Code asks for it.
3. Press **Ctrl+Shift+B** to build.
4. Press **F5** to build, launch and attach the debugger.

Alternative: **Terminal &rarr; Run Task&hellip; &rarr; run clock**.

The window is a 640&times;480 SDL window titled **SDL_bgi**. Click it and press
any key to exit, or click the window's close button.

> If the debugger is not installed, use `sudo apt install gdb`, or use the run
> task instead of F5.

---

## 2. Run from a terminal

```bash
cd ~/MyWorkspace/Project/CG

ROOT="$HOME/.local/share/clock-bgi/root"

LD_LIBRARY_PATH="$ROOT/usr/lib/x86_64-linux-gnu" \
SDL_BGI_PALETTE=BGI \
SDL_VIDEODRIVER=wayland \
./build/AnalogClock
```

`SDL_BGI_PALETTE=BGI` selects the classic 16-colour BGI palette. Without it,
SDL_bgi uses its brighter modern palette. `SDL_VIDEODRIVER=wayland` is needed on
this machine because SDL2 otherwise picks the X11 backend, which currently
stalls while creating the window. On an X11-only system, omit that line.

To stop: press any key while the window has focus, click the window close
button, or from another terminal:

```bash
pkill -x AnalogClock
```

---

## 3. Build manually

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

If SDL_bgi was installed system-wide instead:

```bash
g++ -std=c++17 AnalogClock.cpp -o build/AnalogClock -lSDL_bgi -lSDL2 -lm
```

---

## 4. Run under Turbo C++ 3.0

1. Start Turbo C++ in DOSBox.
2. Open `AnalogClock.cpp`.
3. **Alt+F9** to compile, **Ctrl+F9** to run.
4. Any key stops the animation.

If compilation complains about the BGI path, edit the top of
`AnalogClock.cpp`:

```cpp
#define BGI_PATH "C:\\TURBOC3\\BGI"
```

---

## 5. What you should see

- Black background, white circular dial centred at `(320, 240)`, radius 150
- 12 cyan hour ticks, longer at 12 / 3 / 6 / 9
- Red hour hand (short), green minute hand (medium), yellow second hand (long)
- White digital time below the dial, e.g. `14:30:45`
- The display refreshes once per second

---

## 6. Troubleshooting

| Problem | Fix |
|---|---|
| `error while loading shared libraries: libSDL2_bgi.so` | set `LD_LIBRARY_PATH` to `$ROOT/usr/lib/x86_64-linux-gnu` |
| `graphics.h: No such file` | run the setup in `config.md`, or check the `-I` paths |
| `cannot find -lSDL_bgi` | check the `-L` path, or install SDL_bgi system-wide |
| `conio.h: No such file` | source guard missing; use the committed `AnalogClock.cpp` |
| Window is 800&times;600 / clock off-centre | use `SDL_BGI_RES=VGA` or `gm = SDL_640x480` |
| Very slow or frozen drawing | make sure `sdlbgifast()` and `refresh()` are present |
| Window never appears / hangs at startup | use `SDL_VIDEODRIVER=wayland`; on X11-only systems use `SDL_VIDEODRIVER=x11` |
| Key press does not exit | click the window first; or `pkill -x AnalogClock` |
| `debug adapter process has failed` | install `gdb`, or run the task instead of F5 |

---

## 7. Verify the algorithms without a display

The project was tested with a recording mock of `graphics.h`:

- horizontal / vertical / diagonal / steep Bresenham lines
- all eight octants
- circle radius accuracy and eight-way symmetry
- hand endpoints at 0&deg;, 90&deg;, 180&deg;, 270&deg;
- zero-padded `HH:MM:SS` formatting

The mock and tests live outside the repository (temporary verification only);
the real rendering is verified with SDL_bgi.
