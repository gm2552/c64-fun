# basic-wedge

A Commodore 64 BASIC wedge, written with [Oscar64](https://github.com/drmortalwombat/oscar64), that adds a `HELLO` command to BASIC V2.

```
LOAD"BASIC-WEDGE",8
RUN
HELLO COMMAND INSTALLED.

READY.
HELLO
HELLO C64 WORLD!
```

![The HELLO command running in the VICE x64sc emulator](images/vice-screenshot.png)

## Using the command

`HELLO` works in direct mode and in programs:

```basic
10 HELLO:PRINT "AGAIN":HELLO
20 IF 1 THEN:HELLO
```

After `THEN`, the colon is required. `IF 1 THEN HELLO` gives `?SYNTAX ERROR`, because BASIC bypasses the wedge's hook there.

## How it works

The wedge hooks BASIC's "execute statement" vector at `$0308`. For `HELLO`, it saves BASIC's zero page (`$02-$8F`), calls the C function `hello_command()`, and restores it. All other statements go to the original handler.

The program stays where it loads. To protect it, the installer moves the start of BASIC memory to `$3001`, leaving about 10K less memory for BASIC. **Installing erases any BASIC program in memory**, so install the wedge before loading or typing your program.

## Changing the command

Edit `hello_command()` in `src/main.c`. It's ordinary C.

- **Size:** code, data, heap and C stack must fit below `BASIC_START` (`$3000`). If the build runs out of room, raise it. BASIC loses the same amount of memory.
- **Heap and stack:** each is 1K, set by the pragmas near the top of the file. The build can't detect running out of either at runtime.
- **BASIC's zero page:** while your code runs, BASIC's values are in `basic_zeropage[address - 2]`. Reading arguments, such as `HELLO 5`, needs additional work.
- **Returning:** return normally. Don't call `exit()` or jump into BASIC.
- **Command name:** the name is matched in assembly in `wedge`. If you change it, update the comparisons and the number of characters skipped. BASIC tokenizes keywords, so a name containing one (such as `PRINT` or `TO`) won't match as plain text.

## Building

### Requirements

- Oscar64 (tested with 1.32.273)
- [VICE](https://vice-emu.sourceforge.io/), which provides the `x64sc` emulator and the `c1541` disk tool
- Optional: VS Code with the [VS64](https://marketplace.visualstudio.com/items?itemName=rosc.vs64) extension

### VS Code

Open the project folder and run **Terminal > Run Build Task** (`Cmd+Shift+B` on macOS, `Ctrl+Shift+B` elsewhere). The program is written to `build/basic-wedge.prg`. The settings are in `project-config.json`.

### Command line

From the project folder:

```sh
mkdir -p build
oscar64 -tf=prg -O2 -o=build/basic-wedge.prg src/main.c
```

Editors that check the code with clang may report errors for `__asm` and `__export`. These are Oscar64 extensions and compile normally.

## Packaging

The `.prg` file is all you need for some deployment methods. To make a `.d64` disk image:

```sh
c1541 -format "basic wedge,01" d64 build/basic-wedge.d64 \
      -write build/basic-wedge.prg basic-wedge
```

This creates a new image, replacing any existing one with that name. To check its contents:

```sh
c1541 -attach build/basic-wedge.d64 -list
```

## Running in VICE

To load and run the program automatically, use either file:

```sh
x64sc -autostart build/basic-wedge.prg
x64sc -autostart build/basic-wedge.d64
```

To do it by hand, attach the disk image to drive 8 (**File > Attach disk image**), then type:

```
LOAD"BASIC-WEDGE",8
RUN
```

In VS Code, you can also press `F5` with the **Launch Vice** configuration selected. VS64 may need the path to VICE set in its extension settings.

## Deploying to a real C64

These steps use standard methods but haven't been tested with this project on real hardware. Use whichever matches your equipment. On each, finish by typing `RUN`.

### SD card drive (SD2IEC and similar)

1. Copy `basic-wedge.prg` to the SD card. A short FAT filename may be shown differently on the C64, so check the directory with `LOAD"$",8` and then `LIST`.
2. Insert the card, connect the drive to the C64's serial port and turn everything on.
3. Type `LOAD"BASIC-WEDGE",8`, using the name shown in the directory.

You can instead copy the `.d64` and mount it using your device's commands or buttons. These vary by device and firmware.

### Ultimate 64 or 1541 Ultimate

1. Copy the `.prg` or `.d64` to a USB stick or SD card, or transfer it over the network if your device is set up for that.
2. Select the file in the Ultimate menu. Run the `.prg` directly, or mount the `.d64` on drive 8.
3. If you mounted the disk, type `LOAD"BASIC-WEDGE",8`.

### Floppy disk

To write a real 5.25" disk from a modern computer, you need a compatible drive such as a 1541, an adapter such as a ZoomFloppy, and [OpenCBM](https://github.com/OpenCBM/OpenCBM). With the drive set to device 8:

```sh
d64copy build/basic-wedge.d64 8
```

**This overwrites the whole disk.** Move the disk and drive to the C64 (or reconnect the drive), then type `LOAD"BASIC-WEDGE",8`.

## Notes

- **Loading BASIC programs:** after installing, use `LOAD"NAME",8`, which loads at the new start of BASIC. `LOAD"NAME",8,1` loads a program at its saved address. For one saved from the usual `$0801`, that overwrites the wedge.
- **Saved programs:** a program that uses `HELLO` needs the wedge installed before it runs.
- **Removing the wedge:** reset or power-cycle the C64.
- **Compatibility:** other software that hooks `$0308` or uses the memory from `$0801` to `$2FFF` may conflict with the wedge.

## AI Disclaimer

At one time--a very long time ago--I was much more skilled at working with a Commodore 64. But that space in my mind was cleared out over time and replaced with other things. What's more, I never write C code for a Commodore 64 back then, so that aspect of developing for Commodore 64 is all new to me. 

Therefore, as I reacquaint myself with the C64 and learn how to write C programs for a C64, I am leaning on Claude Code to help me sort out how it works.
