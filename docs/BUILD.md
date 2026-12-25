# Building STAX

How to get a clean build and run the tests, on a fresh machine. The what is in [../spec.md](../spec.md) and
[../PLAN.md](../PLAN.md); this is the toolchain and its location.

## The OO-2 SDK

- **Version:** 0.3.0 (OODOS 2.13), pinned in [../README.md](../README.md). Do not build anything from the OOCS repos' sources.
- **Download** (linux-arm64): `https://assets.oneoffendeavors.com/oo-2/sdk/0.3.0/oo2-sdk-0.3.0-linux-arm64.tar.gz`.
- **Install** to `~/oo2-sdk/` (a sibling of `workspace/`, outside the repo so the repo never carries the toolchain):
  ```
  mkdir -p ~/oo2-sdk
  curl -sSL https://assets.oneoffendeavors.com/oo-2/sdk/0.3.0/oo2-sdk-0.3.0-linux-arm64.tar.gz \
    | tar xz -C ~/oo2-sdk
  # -> ~/oo2-sdk/oo2-sdk-0.3.0-linux-arm64/   (bin/, include/, lib/, cfg/, asminc/, README.txt)
  ```
- The folder is self-contained: `bin/cl65`, `ca65`, `ar65`, `ld65`, `od65`, `oo2-mkcard`, `oo2-run`, `oo2-test`,
  `ooe-emulator`, `mkfs.oofs`, `oofs`; `include/os.h` + `oodos.h`; `lib/os.lib` + `oodos.lib`; `cfg/*.cfg`;
  `asminc/`. No other install step.
- `VERSION.txt` records the pins it was built from (oocc, oodos, oofs, ooe-6502, the OODOS card build).

## `OO2SDK`

The Makefile takes `OO2SDK`, the folder holding `bin/` and `README.txt`. Set it once for the session:

```
export OO2SDK=~/oo2-sdk/oo2-sdk-0.3.0-linux-arm64
make            # build/STAX.816, its map and labels
make app        # build/STAX.APP: the bundle, the game as it ships
make card       # build/STAX.img: the test card, OODOS and a volume, STAX:, with the bundle on it
make run        # boot that card in the emulator: start STAX from the debugger (below)
make test       # headless: test/stax.test (+ the engine's, from B3)
make sidtest    # every frame of every song, on a 6502 here
make clean
```

`make OO2SDK=/path/to/...` overrides per invocation. `OO2SDK` is not committed; it is the machine's SDK path.

In `make run` your terminal is COM1, from OODOS 2.13 a terminal of its own with its own shell. STAX needs the
display and the USB keyboard, so typed there it says `stax: video error`: start it on the screen instead. Press
Ctrl-], then at the `debug>` prompt `type STAX\r` (typed on the USB keyboard) and `r` to run on. To see and play it,
put `build/STAX.img` in the Mac app's SD slot or the web page's (Settings, SD card, Insert...).

## Installing the game

`build/STAX.APP` is the whole game. On an OO-2 with it on a mounted volume, copy it to a folder, or to
`SYSTEM:/System/Commands` to run `STAX` from anywhere (OODOS 2.13's `COPY` copies a folder whole; 2.4's does not):

```
COPY STAX:/STAX.APP SYSTEM:/System/Commands
```

It is about 13 MB, so `SYSTEM:` must have the room: the SDK's card's has not. Started by a path from some other folder
(`GAMES:/STAX`), the game can't find its files, for OODOS does not tell a program where it is: `CD` there first.

## The OOCS repositories

The game builds and tests with the SDK alone: no clone of an OOCS repository is kept beside this one. Start from
the SDK (its `README.txt`, its headers, and the development guide it names). When that is not enough, these are
the files to read on the forge:

| Repo | What it has |
| --- | --- |
| `oocs` | `docs/oo2-development.md` (SDK: build, cards, run, test, debug); `examples/starter` (the Makefile and `oo2-test` script to copy); `livery/` (the OO-2 plate this game carries, already in [../art/livery/](../art/livery/)); `AGENTS.md` (the testing rules) |
| `oodos` | `docs/oodos2-programmers-guide/` (ch 2 memory, 4 the C wrappers, 5 files, 7 input+timing, 8 video, 9 sound, 3 every call); `test/oo2/progs/` (`vidt.c`, `sndt.c`, `devt.c`) |
| `oocc` | `doc/oodos.md` (C on OODOS: banks, stack, code size); `spec/abi-65816.md` (assembly, when C measures too slow) |
| `oo-2` | `hw/design.md`, "Video" and "Sound" (the cards' commands and records) |
| `ooe-6502` | the emulator (behind `oo2-test`/`oo2-run`) and its headless/debugger scripting |

**Never commit to them from here.** Issues for them are filed in their own repositories. If the game needs
something OODOS lacks, or the SDK doesn't say what the game needs to know, write a request in
[../reference/](../reference/), ready to file in the repository concerned, and stop.

## Conventions (fixed for this project)

- **Build target is the emulator.** `oo2-test` boots the card headless; a test that does not run the game in the
  emulator proves the engine, not the game.
- **Build from clean** (`make clean test`) before claiming a unit.
- **Prove a check can fail**: plant the fault, see the test catch it, take the fault out.
- **Assets are made by `tools/`**, run `python3 -I`, deps in `tools/requirements.txt`; the livery PNGs are copied
  from `art/livery/`, never redrawn.
- **No Digital Research text or code**, no trademarked names, every tune/picture/sound original
  ([../TRADEMARKS.md](../TRADEMARKS.md)).
