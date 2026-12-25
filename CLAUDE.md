# One Off Stax — working here

## What this is

A falling-block game for the OO-2 under OODOS 2.x, `STAX`, written in C with the OO-2 SDK. The spec is
[spec.md](spec.md), the units of work are [PLAN.md](PLAN.md), the screens are [mockups/](mockups/). The work itself is
tracked in Gitea (below). Start with the spec, then oocs's `docs/oo2-development.md` and the OODOS 2.x Programmer's Guide.

- **Done** is One Off Stax 1.0, accepted by the owner (B11): ten jobs, each with its backdrop and song, then
  overtime; the keyboard and a gamepad; settings and the high score kept.
- **Out of scope:** changing an OOCS repository from here; anything not original (see *How to work*).
- **Stage:** open for extension, closed for change, as in oocs. Nothing of One Off Stax has been published yet, so
  anything here may still change until 1.0 is. After that it is only extended.
- **Source of truth:** [spec.md](spec.md) (where the plan and the spec disagree, the spec wins), the
  [mockups](mockups/) for how it looks, and the STAX board for what is planned and decided.

## Where things are

- **This repo:** `stax`, on the forge, which is `origin`. GitHub is only ever a mirror, never the origin. It is
  published, so nothing private goes in it: no host names, home paths, addresses, personal details or credentials
  (oocs `AGENTS.md`, "Content"). The machine's environment sheet has those.
- **The OO-2 SDK** is the toolchain: oocc (`cl65 -t oodos`), `os.h` and `os.lib`, the emulator and the
  `oo2-mkcard`, `oo2-run` and `oo2-test` tools, in one download (oocs `docs/oo2-development.md`). The Makefile names
  it by `OO2SDK` and calls its tools by full path; the version is pinned in the README. Build nothing from the OOCS
  repos' sources. Where it is, how to get it, and the `OO2SDK` convention: [docs/BUILD.md](docs/BUILD.md).
- **The OOCS repos** (`oocs`, `oodos`, `oo-2`, `oocc`, `ooe-6502`) are the platform's own projects: the family and
  its SDK, the operating system, the machine, the C compiler and the emulator. The game depends on the OO-2 SDK
  alone, and no clone of them is kept beside this one: what the game needs to know comes from the SDK (its
  `README.txt`, its headers and the development guide it names). A file of one of them can be read on the forge
  when a question needs it. Issues for them are filed in their own repositories; never commit to them from here.
- **The model to copy:** oocs's `examples/starter` (its Makefile and `oo2-test` script).
- **If the game needs something OODOS doesn't have,** or the SDK doesn't say what it needs to know, write a request
  (what, why, what the game does without it) ready to file in the OOCS repository concerned, put it in
  `reference/`, and stop for the owner. Don't patch an OOCS repo from this one.

## Where work is tracked

- **In Gitea, not in this repo,** by the process in oocs's `AGENTS.md` ("Where work is tracked"): plans, the owner's
  decisions (quoted, with the date), reviews and the backlog are issues in this repository, on the
  **STAX board**: Backlog, Next, In progress, Waiting on owner,
  Ready to merge, Done. An issue names what it waits on (its dependencies) and its milestone.
- Each unit of [PLAN.md](PLAN.md) from B7 on has an issue. PLAN.md says what a unit is; the issue says where it
  stands. B0 to B5 were merged before the board and have none; B6 has only its fixes (stax issue 1); the gamepad,
  left out of B1, is stax issue 7.
- A pull request says `Closes #<issue>`. The owner merges it.
- Agents push and comment as their own Gitea accounts, never with the owner's key.
- New issues use the templates in `.gitea/ISSUE_TEMPLATE/`.

## How to work

- **One worktree a unit:** `stax.worktrees/<unit>` (a sibling of this repo) on a branch `feat/<unit>` (`feat/b0-scaffold`, ...).
  Never work on `main`. The owner merges.
- **Generated assets are made by `tools/`,** never edited by hand: change the script and run it again. The mockups
  are generated too (`tools/ooe_mock640.py`); the game's drawing must stay the same design, so draw the UI sheet
  from the same code.
- **Large files:** the songs' reference renders are MP3s; don't commit WAV renders of the songs, `.SCR` screens or
  build output (they are rebuilt). Effect WAVs are small and stay.
- **Python** for tools: run as `python3 -I`; their requirements are in `tools/requirements.txt`.
- **No Digital Research text or code**, no trademarked names or art, and every tune, picture and sound original.

## How work is run, and how it reaches the owner

The lifecycle is the **`sdlc` skill** (`code-monkeys/007/skills/sdlc`). Each unit of [PLAN.md](PLAN.md) is tier
`undeployed`: it builds files verified in the emulator and ships nothing to a runtime.
The campaign's own state (its survey) is in `.sdlc/campaign.json`; a unit's state is `.sdlc-state.json` at its
worktree's root (gitignored).

<!-- sdlc:begin -->
release.merge_by: host
verify.require_negative: true
tracker: gitea
roles.coordinator: claude-coord
roles.builder: claude-builder
skill.min_version: 1.6.1
setup.roles: coordinated
setup.model: oocs
milestone.current: STAX 1.0
harvest.last: B0 to B10 (2026-12-25, issue 21)
setup.accepted: 2026-12-25
<!-- sdlc:end -->

The first two are the skill's defaults, pinned so a change to the defaults can't move this project.

- **The coordinator only coordinates; builders build,** as in oocs. `claude-coord` plans, briefs and checks and
  talks to the owner; a unit's code, tests and docs are built by a builder (`claude-builder`). B0 to B10 were built
  by the coordinator itself, before this was written down here; what is left is mostly the owner's (B11).
- **Where it stands** (`milestone.current`): one milestone, **STAX 1.0**. B0 to B10 are merged; B11, the owner's
  acceptance, is open.
- **How a build reaches the owner:** the verified card image, copied to the workspace's `images/` folder as
  `stax-b<unit>-<name>.img` at the end of a unit; for B11 an acceptance card with a list of what to try, on its
  issue. The owner merges; that is the acceptance of a pull request.

### What is copied from the model, oocs

- **Copied:** tracking on a Gitea board with an issue for each unit, the six columns and the owner's decisions
  quoted; the two agents' accounts; the owner merging pull requests; the testing rules (proportion, nothing
  pinned).
- **Left out:** release trains and the family's pins (one game, one campaign); the assets site until 1.0 is
  published; running the gate through `gate.sh` (the game's test is short and runs where the session is). If a
  run ever becomes heavy, use the installed fleet tool, `~/.config/sdlc/tools/gate.sh` (its `README.md` is beside
  it); it needs no clone of oocs.

### What `verify` means here

- **The emulator is the target.** A test that doesn't boot OODOS in the emulator and run the game proves the
  engine, not the game. Both are needed.
- **Prove each check can fail** while verifying: plant the fault (a wrong pixel in the sheet, a changed note, a
  broken kick entry), see the test catch it, then take the fault out. Don't commit must-fail cases or pinned
  sizes, counts or times (the OOCS testing rules); a measurement is reported.
- **A pixel test that compares nothing fails.** Check the region's size and that it isn't all one colour.
- **The gate** is a build from clean and the test (`make clean test`), once, before claiming a unit. Its time has
  not been measured: write it here at the next run. Why from clean: the tools' outputs and the card are in
  `build/`, and a stale file passes tests it shouldn't.
- **Worktrees omit gitignored files.** If a test skips there for want of one, that is a failure to report, not a
  pass.
- **Traps of `oo2-test`.** From B7 to the SDK 0.3.0 move, tests that look at a moment in time stopped the work
  seven times, and never for a fault in the game (stax issues 4, 5 and 21). Once the game was blamed and a fix
  approved, then taken out again (`c79bf7c`, `2cd831c`). The owner, 2026-12-17: "take the fix out, did you write
  tests following the testing methods in the SDLC? what does the test prove, can it really break, etc... I think we
  need a test review, this is usually when we start usless thrashing with testing." So:
  - `wait` for a line the game says, or look at a screen that has settled; don't `sleep` and then look at
    something that is still changing.
  - Check what stays, not what passes: nothing shorter than a few frames (the edge of the line flash, the tick as
    a song stops).
  - Let a key go after the `wait` for the line it causes, not while that line is printing.
  - A step fails after 60 seconds of the computer's time: split a longer stretch into several `wait`s.
  - Match a count with what comes before it: "0 failed" is also in "10 failed".
  - When one of these fails, look at the test's timing before the game.
- **On any test failure: stop,** write down what failed and the fix you propose, and ask before changing code or
  tests.
