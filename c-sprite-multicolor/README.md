# c-sprite-multicolor

A small Commodore 64 demo written in C with the [oscar64](https://github.com/drmortalwombat/oscar64) compiler. This is a multicolor take on the classic C64 balloon sprite example: a white balloon with a blue and red Commodore logo (hardware sprite 0, double-sized) bounces around the screen, synced to the VIC-II raster.

![The multicolor Commodore balloon sprite bouncing around the screen in VICE](docs/screenshot.png)

## Requirements

- [oscar64](https://github.com/drmortalwombat/oscar64) (`brew install oscar64` on macOS)
- [VICE](https://vice-emu.sourceforge.io/) for emulation (`brew install vice`; provides `x64sc` and `c1541`)
- Optional: [Ninja](https://ninja-build.org/) and VS Code with the [VS64](https://marketplace.visualstudio.com/items?itemName=rosc.vs64) extension, which this project was generated with

## Project layout

```
src/main.c           Program source
project-config.json  VS64 project config (toolkit: oscar64)
build/               Build output (git-ignored), including c-sprite.prg
```

## Build

### From the command line

```sh
oscar64 -n -tf=prg -o=build/c-sprite.prg src/main.c
```

Add `-g` for debug info and `-O2` for an optimized build. The VS Code build uses `-n -g -tf=prg -O0 -dDEBUG`.

### From VS Code

Open the folder with the VS64 extension installed and run the default build task (**Terminal → Run Build Task**, or `Cmd+Shift+B`). VS64 generates `build/build.ninja` and invokes Ninja, producing `build/c-sprite.prg`.

## Run on VICE

```sh
x64sc -autostartprgmode 1 build/c-sprite.prg
```

Or simply `x64sc build/c-sprite.prg`, which autostarts the program. You can also drag the `.prg` onto the emulator window.

From VS Code, use the **Launch Vice** configuration in `.vscode/launch.json` (build, then launch). **Attach Vice** connects to a running VICE started with the binary monitor on port 6502 (`x64sc -binarymonitor`).

## Package as a disk image

A `.prg` can be put on a `.d64` disk image for use with real hardware or disk-based emulation:

```sh
c1541 -format "c-sprite,01" d64 build/c-sprite.d64 -write build/c-sprite.prg c-sprite
```

Check the contents with `c1541 build/c-sprite.d64 -list`.

On VICE, attach and load it with:

```sh
x64sc build/c-sprite.d64
```

or at the BASIC prompt: `LOAD"C-SPRITE",8,1` then `RUN`. (Because the program starts with a BASIC `SYS` stub, plain `LOAD"C-SPRITE",8` and `RUN` also work.)

## Run on a real C64

You need a way to get the program onto the machine. Any of these work:

- **SD card devices** (SD2IEC, Ultimate 64 / Ultimate-II+, Pi1541, 1541 Ultimate): copy `c-sprite.prg` or `c-sprite.d64` to the card, mount it, then at the BASIC prompt:
  ```
  LOAD"C-SPRITE",8,1
  RUN
  ```
  On an Ultimate, you can also select the file from its menu and choose **Run**.
- **Real 1541 / compatible drive**: transfer the `.d64` to a physical disk with a tool such as [OpenCBM](https://github.com/OpenCBM/OpenCBM) (XUM1541/ZoomFloppy cable), then load and run as above.
- **Tape**: not set up in this project.

The program uses only standard hardware (VIC-II sprites, default screen at `$0400`) and runs on both PAL and NTSC machines.

## How it works

- The 64-byte sprite shape is aligned on a 64-byte boundary (`#pragma align`) so its VIC-II block number is `address >> 6`.
- The sprite is multicolor, which trades horizontal resolution for color: each row is 12 double-wide pixels instead of 24, with 2 bits per pixel. The comment beside each row in `src/main.c` draws it, but the hex bytes are what the program uses.

  | Bits | Art | Color | Source |
  |------|-----|-------|--------|
  | `00` | `.` | Transparent | |
  | `01` | `B` | Blue | Shared multicolor 0 (`vic.spr_mcolor0`, `$D025`) |
  | `10` | `W` | White | Sprite 0's own color (`$D027`) |
  | `11` | `R` | Red | Shared multicolor 1 (`vic.spr_mcolor1`, `$D026`) |

  The two shared colors apply to every multicolor sprite. Multicolor mode is turned on by the sixth argument to `spr_set`.
- `spr_init` / `spr_set` / `spr_move` from oscar64's `<c64/sprites.h>` configure and move the sprite, including the 9th X bit in `$D010`.
- `vic_waitBottom()` / `vic_waitTop()` limit the loop to one update per frame.
- The sprite reverses direction when it hits the edges of the visible area.

## AI Disclaimer

At one time--a very long time ago--I was much more skilled at working with a Commodore 64. But that space in my mind was cleared out over time and replaced with other things. What's more, I never write C code for a Commodore 64 back then, so that aspect of developing for Commodore 64 is all new to me. 

Therefore, as I reacquaint myself with the C64 and learn how to write C programs for a C64, I am leaning on Claude Code to help me sort out how it works.