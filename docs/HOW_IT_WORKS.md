# How it works

## Two groups instead of eight players

The minigames know four players, and that stays so. When a board starts a four-player minigame, `src/nexpy_8p.c` runs it twice:

1. It chooses a group of four, writes these four into the game's player slots 1 to 4 and starts the minigame.
2. It keeps the ranking, puts the other four into the slots and starts the same minigame again.
3. It restores all eight players and merges both rankings into places 1 to 8. Between the two groups, chance decides each pair of places.

`src/heats.h` chooses the groups. It counts how often two players have met and takes the split where the sum is lowest. Equal splits are drawn at random, and the same split never comes twice in a row unless there is no other choice. People are spread evenly, so nobody plays alone against CPU players while the other group is full of people.

## Patching the program files

`tools/rplpatch.py <original> <patched> <object> [<edit file>]` adds the code of a compiled object to an RPX or RPL. The names in the C source say what happens:

| Name | Meaning |
|---|---|
| `hook_<symbol>` | replaces the game function `<symbol>` |
| `orig_<symbol>` | calls the original function |
| any other game symbol, declared `extern` | is called in the game directly |

The `.edit` files change single instructions, mostly array sizes and loop limits that were made for four players:

| Line | Meaning |
|---|---|
| `imm <address> <old> <new>` | another number in an instruction |
| `op <address> <old> <new>` | another instruction |
| `call <address> <old or -> <symbol>` | a call into the new code |
| `tab <address> <symbol>` | a reference to a new table |

The old value is checked, so a wrong game version stops the build instead of producing a broken file.

## Program files

| File | Part of the game | Changes |
|---|---|---|
| `nexpy.rpx` | main program | groups, remotes, texts, eight player records |
| `menu.rpl` | menu | player count screen, Miis for players 5 to 8 |
| `npg001.rpl` | GamePad Island | player lists, turn order, roulettes, bridge duel |
| `npg002.rpl` | Mii Fashion Plaza | clothes pick in two parts, duels, overview |
| `npg003.rpl` | Teammate Madness | two tables that take turns |
| `npg009.rpl` | The Balldozer | eight rankings, ball counts |
| `npg027.rpl` | Highway Rollers | player lists, dice, square events |

## Memory

Eight characters do not fit into heap 0 of the game (28 MB). The patch sends large blocks to heap 5. Test builds log `noalloc` or `alloc error` when something does not fit.

## Pictures

Nothing from the game is stored here. `tools/make_shirts.py` recolours the game's own outfits for players 5 to 8, and `tools/make_digits.py` makes the digit 8 of the menu from the game's own 3. Both work on your dump during the build.
