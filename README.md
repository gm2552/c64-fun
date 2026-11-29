# C64 Fun

My origin story as a software developer began with a Commodore 64. Although I do much more modern development these days in Java, Spring, and AI, there's still a special place for that old beige bread bin that set me on the career path I've chosen.

I now own a [Commodore 64 Ultimate](https://commodore.net/computer/) which is an amazing machine. It's built on modern hardware and has a few capabilities that didn't even exist in 1982. But fundamentally it's still very much a Commodore 64.

I've been tinkering with ways to blend modern software development with retro-computing on the Commodore 64. This repository is where I'll put some of my experiments. I hope you enjoy.

## My Retro-C64 Bag of Tools

Here are a few of the things I've been using and looking into using on this retro journey.

### Development Tools

- [VS64](https://marketplace.visualstudio.com/items?itemName=rosc.vs64) - Commodore 64 development environment for VS Code.

#### C Development

- [Oscar64](https://github.com/drmortalwombat/oscar64) - Optimizing C/C++ compiler for the Commodore 64.

#### Assembly Development

- [Kick Assembler](https://www.c64-wiki.com/wiki/KickAssembler) - 6502 assembler with scripting and macro capabilities.

#### Java Development

- [Java Grinder](https://github.com/mikeakohn/java_grinder) - Compiles Java bytecode to native assembly, including 6502.
- [naken_asm](https://www.mikekohn.net/micro/naken_asm.php) - Assembler used in conjunction with Java Grinder.

#### VICE Command-Line Utilities

- [petcat](https://vice-emu.sourceforge.io/vice_16.html) - Converts between plain-text BASIC source, tokenized PRG files, ASCII, and PETSCII.
- [c1541](https://vice-emu.sourceforge.io/vice_14.html) - Creates and manipulates Commodore disk images.
- [cartconv](https://vice-emu.sourceforge.io/vice_15.html) - Creates, converts, inspects, and validates cartridge images.
- [vsid](https://vice-emu.sourceforge.io/vice_2.html) - Standalone SID music player.
- [x64sc](https://vice-emu.sourceforge.io/vice_2.html) - Cycle-accurate C64 emulator with command-line support for automated execution and testing.

### VICE Emulator

- [VICE](https://vice-emu.sourceforge.io/) - Versatile Commodore emulator.

#### VICE MCP Servers

- [mcp-vice-emu](https://github.com/axewater/mcp-vice-emu) (tested)
- [ViceMCP](https://github.com/barryw/ViceMCP)
- [vice64-mcp](https://glama.ai/mcp/servers/nutshot2000/vice64-mcp)
- [vice-mcp](https://github.com/barryw/vice-mcp)

### Commodore 64 Ultimate (C64U)

#### API and Command-Line Tools

- [C64U REST API Documentation](https://1541u-documentation.readthedocs.io/en/master/api/api_calls.html)
- [C64U CLI](https://github.com/fredsa/c64u) - Command-line interface for interacting with the C64U.

#### Remote Access and Display

- [C64 Ultimate Toolbox](https://github.com/amiantos/c64-ultimate-toolbox)
- [Stream64](https://github.com/mbosschaart/Stream64)

#### C64U MCP Servers

- [Ultimate64MCP](https://github.com/mbosschaart/Ultimate64MCP)
- [C64 Ultimate Development MCP](https://github.com/azcoigreach/c64-ultimate-mcp)

### Networking Libraries

- [ultimate-uci-oscar64](https://github.com/xahmol/ultimate-uci-oscar64) - Potential HTTP and networking library for Oscar64 and the C64U.
- [libuci](https://github.com/c64uploader/libuci) - Potential TCP networking library for the C64U.
