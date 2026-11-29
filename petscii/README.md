# petscii

A "hello world" program in Commodore 64 BASIC that shows how symbolic control codes in a plain-text source file are translated to PETSCII. It clears the screen, then prints `HELLO` in red and `WORLD!` in white.

![The program's output in the VICE x64sc emulator](docs/screenshot.png)

The text stays white after the program ends because nothing changes the color back.

## Control codes

The source, `src/main.bas`:

```basic
10 REM *** BASIC PROGRAM ***
20 PRINT "{clear}{red}HELLO {white}WORLD!"
```

You can't type a "clear screen" or "turn red" character into most modern editors, so the source names them in braces. The build replaces each name with a single PETSCII byte:

| Source    | PETSCII (hex) | Decimal | Effect                         | `LIST` shows (in reverse video) |
|-----------|---------------|---------|--------------------------------|---------------------------------|
| `{clear}` | `$93`         | 147     | Clear the screen, home cursor  | Heart                           |
| `{red}`   | `$1C`         | 28      | Set the text color to red      | `£`                             |
| `{white}` | `$05`         | 5       | Set the text color to white    | `E`                             |

This is the program listed on the C64 after running it. Each name in braces is now one reverse-video character inside the quotes:

![The program listing in VICE, showing control codes as reverse-video characters](docs/listing.png)

It's the same way the C64 displays these codes when you type them in quote mode (for example, `SHIFT`+`CLR/HOME` or `CTRL`+`3` between quotes).

The bytes are also visible in the built file (`xxd build/petscii.prg`). In the third row, `93 1c` follows the opening quote (`22`), and `05` comes just before `WORLD!`:

```
00000000: 0108 1d08 0a00 8f20 2a2a 2a20 4241 5349  ....... *** BASI
00000010: 4320 5052 4f47 5241 4d20 2a2a 2a00 3508  C PROGRAM ***.5.
00000020: 1400 9920 2293 1c48 454c 4c4f 2005 574f  ... "..HELLO .WO
00000030: 524c 4421 2200 0000                      RLD!"...
```

The first two bytes are the load address, `$0801`. `REM` and `PRINT` are also stored as single bytes (`$8F` and `$99`).

## Building

Use either VS64 or `petcat`. For this source, both produce identical `.prg` files.

### VS Code

Requires the [VS64](https://marketplace.visualstudio.com/items?itemName=rosc.vs64) extension, Python 3 and [Ninja](https://ninja-build.org/).

Open the `petscii` folder and run **Terminal > Run Build Task** (`Cmd+Shift+B` on macOS, `Ctrl+Shift+B` elsewhere). The program is written to `build/petscii.prg`. The settings are in `project-config.json`.

### Command line

`petcat` is included with [VICE](https://vice-emu.sourceforge.io/). From the project folder:

```sh
mkdir -p build
tr 'A-Z' 'a-z' < src/main.bas | petcat -w2 -o build/petscii.prg
```

`-w2` tokenizes the text as BASIC V2. The `tr` step is needed because `petcat` expects lowercase source: lowercase letters become the C64's normal (unshifted) letters, while uppercase ones become shifted characters, and uppercase keywords aren't recognized. `tr` lowercases everything, including text in quotes, so it isn't suitable for programs that rely on mixed case.

To convert the program back to text:

```sh
petcat -2 build/petscii.prg
```

`petcat` prints its own names for some codes, such as `{clr}` for `{clear}` and `{wht}` for `{white}`. Code names can differ between tools, so check each tool's list before using others.

## Packaging

The `.prg` file is all you need for some deployment methods. To make a `.d64` disk image with `c1541` (included with VICE):

```sh
c1541 -format "petscii,01" d64 build/petscii.d64 \
      -write build/petscii.prg petscii
```

This replaces any existing image with that name. To check its contents:

```sh
c1541 -attach build/petscii.d64 -list
```

## Running in VICE

To load and run the program automatically, use either file:

```sh
x64sc -autostart build/petscii.prg
x64sc -autostart build/petscii.d64
```

To do it by hand, attach the disk image to drive 8 (**File > Attach disk image**), then type:

```
LOAD"PETSCII",8
RUN
```

The program clears the screen as soon as it runs. Type `LIST` afterward to see the listing.

In VS Code, you can also press `F5` with the **Launch Vice** configuration selected. VS64 may need the path to VICE set in its extension settings.

## Deploying to a Commodore 64 Ultimate (C64U)

These steps haven't been tested with this project on real hardware. They also apply to the Ultimate 64 and 1541 Ultimate, though features vary by device and firmware.

### USB stick or SD card

1. Copy `petscii.prg` or `petscii.d64` to the storage device, or transfer it over the network if your machine is set up for that.
2. Select the file in the Ultimate menu.
3. Run the `.prg` directly. For the `.d64`, mount it on drive 8, then type `LOAD"PETSCII",8` and `RUN`.

### Over the network

With the web remote control service enabled on the machine, the [REST API](https://1541u-documentation.readthedocs.io/en/master/api/api_calls.html) can load and run the program in one step. From the project folder, replacing `<c64u-address>` with your machine's IP address or host name:

```sh
curl -X POST --data-binary @build/petscii.prg \
     "http://<c64u-address>/v1/runners:run_prg"
```

If you've set a network password, add `-H "X-Password: <password>"`. Running a program this way resets the machine, so any unsaved work on it is lost.

## Deploying to a real C64

These steps use standard methods but haven't been tested with this project on real hardware. Use whichever matches your equipment.

### SD card drive (SD2IEC and similar)

1. Copy `petscii.prg` to the SD card.
2. Insert the card, connect the drive to the C64's serial port and turn everything on.
3. Check the filename with `LOAD"$",8` and then `LIST`, since it may differ from the name on your computer.
4. Type `LOAD"PETSCII.PRG",8` (using the name shown in the directory), then `RUN`.

You can instead copy the `.d64` and mount it using your device's commands or buttons, then type `LOAD"PETSCII",8` and `RUN`.

### Floppy disk

To write a real 5.25" disk from a modern computer, you need a compatible drive such as a 1541, an adapter such as a ZoomFloppy, and [OpenCBM](https://github.com/OpenCBM/OpenCBM). With the drive set to device 8:

```sh
d64copy build/petscii.d64 8
```

**This overwrites the whole disk.** Move the disk and drive to the C64 (or reconnect the drive), then type `LOAD"PETSCII",8` and `RUN`.

## AI Disclaimer

At one time--a very long time ago--I was much more skilled at working with a Commodore 64. But that space in my mind was cleared out over time and replaced with other things.

Therefore, as I reacquaint myself with the C64, I am leaning on Claude Code to help me sort out how it works.
