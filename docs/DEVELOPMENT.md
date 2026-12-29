# Development

## Checks

| Command | Checks |
|---|---|
| `./build.sh <dump>` | the dump's version, and every patched file against the rules of the console's loader (`tools/rplcheck.py`) |
| `tools/test_heats.sh` | the choice of groups, over many simulated games on the PC (needs `gcc`) |
| `python3 tools/textwidth.py <dump>` | that the new texts fit, measured with the game's font in every language |
| `tools/pack_update.py` | the finished package (`tools/pkgcheck.py`). Do not install one with a `FAIL` line. |

## Texts

The new texts are in `src/nexpy_8p.c`, one row per console language: 0 Japanese, 1 English, 2 French, 3 German, 4 Italian, 5 Spanish, 6 Chinese, 7 Korean, 8 Dutch, 9 Portuguese, 10 Russian, 11 Taiwanese. Letters outside ASCII are written as Latin-1 octal codes.

The box beside the host with the pink hat holds three lines of about 1190 font units. `textwidth.py` prints `WIDER` when a line is longer than the longest one of the game in the same file. Other boxes of the game are wider, so compare with 1190 as well.

## What the console checks and Cemu does not

- **`meta.xml` keeps the ID of the game**, not of the update. Otherwise the game stops with 160-0101.
- **The file table lists every file of the game.** Files that are not in the package are links. Otherwise the game stops with 150-3033.
- **Every package needs a higher `VERSION`** in `tools/pack_update.py`. The part numbers come from it. With the usual signature patches the console compares parts by number only, and would keep an old part with the same number.

When the game stops with an error code, the newest log in `storage_slc/sys/logs/` on the console says why.

## Test builds

Extra compiler flags go behind the dump: `./build.sh <dump> -DAUTOBOOT=8 -DFAST`. Test builds are for the emulator. Build again without flags before you pack.

| Flag | Effect |
|---|---|
| `-DAUTOBOOT=n` | starts a board with n players, presses A by itself and writes a log |
| `'-DBOARD="npg009"' -DBOARDRULE=7` | which board. Rules: `npg001` 0, `npg002` 1, `npg003` 2, `npg009` 7, `npg027` 18 |
| `-DFAST` | no frame limit |
| `-DSKIPMG` | skips the minigames and draws the results |
| `-DMANUAL` | with `AUTOBOOT`: keeps the real menu |
| `-DTOUCH` | presses on the GamePad as well, needed for GamePad Island and 1 vs Rivals |
| `-DPRESS=n`, `-DLANG=n` | frames between two presses of A, language of the new texts |
| `-DSTART=n`, `-DEVENTS=n` | Highway Rollers: first square, step through the square events |
| `-DSTARTSQ=n`, `-DDIE=n` | GamePad Island: first square, fixed die |
| `-DFROMROUND=n -DSPTS=a,b,…` | The Balldozer: first round and points |

## Faults of Cemu 2.6

These also happen with the untouched game:

- It can crash in the menu's preview films.
- It never frees the data of unloaded program parts, about 1 to 2 MB per minigame, so very long games run out of memory.
- With several CPU cores it can freeze in the effect list. The single-core setting in the game profile avoids it.
- It does not know the PowerPC instruction `crnand` and hangs. `build.sh` refuses code that contains it.
