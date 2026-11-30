# Credits and licenses

[← Documentation](README.md)

This project is licensed under the **Mozilla Public License 2.0** (MPL-2.0, [LICENSE](../LICENSE)).
Each source file says so in its `SPDX-License-Identifier` line. MPL-2.0 covers each file: changes
to bbcpu's files are published under MPL-2.0, and programs under other licenses, GPL ones
included, can link bbcpu.

Until 2026-11-30 bbcpu was licensed under the GNU GPL v2 or later. Every author of its code agreed
to the change ([issue #2](https://github.com/bloodborne-native/bbcpu/issues/2)).

## Authors

bbcpu was developed in [bloodborne-recomp](https://github.com/bloodborne-native/bloodborne-recomp)
and moved here with its history, so `git log` has every change.

- **Pablo Souza**: the interpreter, the translator and the recompiled-code runtime.
- **FraSharp**: translator work: the indirect branch cache, direct host calls, guarded returns,
  probes in translated code, and many instructions.
- **Alok K. Dhir**: floating-point control words, FTZ and DAZ, and SSE4A.
- **claitonllemes**: the recompiled-code call path and its function table.
- **deadinside**: bbport, below.

## Built on

- [**bbport**](https://github.com/deadinside28/bloodborne_pc) by deadinside28, the native port of
  Bloodborne this project started from: bbcpu runs the game that port loads.
- [**shadPS4**](https://github.com/shadps4-emu/shadPS4): the PS4 emulator the rendering side of the
  port derives from.

## Libraries

- [Zydis](https://github.com/zyantific/zydis) and Zycore (MIT): the x86-64 decoder, built by
  `build.sh` into `deps/`.

## Prior work

[Box64](https://github.com/ptitSeb/box64) and [FEX](https://github.com/FEX-Emu/FEX) are the
established x86-64 translators for arm64; [Architecture](ARCHITECTURE.md) says why this project
wrote its own. No code is taken from them.

## Disclaimer

Not affiliated with Sony Interactive Entertainment or FromSoftware. *Bloodborne* is a trademark of
Sony Interactive Entertainment. No game code or files are included.
