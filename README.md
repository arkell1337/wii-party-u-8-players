# Wii Party U: 8 Players

**Play the TV boards of Wii Party U with up to eight people instead of four, on a real Wii U.**
Everyone has their own Mii on the board. Four Wii Remotes are enough: they go around, and the game tells you who takes which one.

![Eight Miis at the start of The Balldozer](docs/images/eight-miis.jpg)

> [!IMPORTANT]
> **Bring your own game.** This repository contains no Nintendo code, no game files and no keys.
> You build the update from your own dump of the **European** version.
> The finished package contains code from your copy: **keep it to yourself, never share or upload it.**

[What you get](#what-you-get) · [Install](#install) · [How to play](#how-to-play) · [The boards](#the-boards) · [Known limits](#known-limits) · [Problems?](#problems) · [Building](#build-the-update)

## What you get

- **Eight places in the menu:** the player count screen offers 1 to 8 (2 to 8 on GamePad Island).
- **All five boards of the TV Party:** Highway Rollers, The Balldozer, GamePad Island, Mii Fashion Plaza and Teammate Madness.
- **Every minigame counts for everyone:** a four-player minigame runs twice, with two groups of four, and both results become places 1 to 8.
- **Always new opponents:** the groups change every time. Whoever has met least plays each other next.
- **Own colours and outfits** for players 5 to 8.
- **In your language:** the new texts come in English, French, German, Italian, Spanish, Dutch and Portuguese. In Russian the new texts are in English.
- **Easy to undo:** it installs as an update. The game itself is never changed, and with 1 to 4 players everything is as before.

| Choose 1 to 8 players | Mii Fashion Plaza with eight |
|---|---|
| ![Player count screen with buttons up to 8](docs/images/player-count.jpg) | ![Eight Miis in Mii Fashion Plaza](docs/images/fashion-plaza.jpg) |

## What you need

| | |
|---|---|
| **Game** | Wii Party U, **European version** (`WUP-P-ANXP`, title ID `0005000010137E00`), installed on USB or the console's memory. The American and Japanese versions do not work. |
| **Console** | A Wii U with [Aroma](https://aroma.foryour.cafe/). The guide at [wiiu.hacks.guide](https://wiiu.hacks.guide/) shows how to set it up. |
| **Installer** | [WUP Installer GX2](https://github.com/Fangal-Airbag/wup-installer-gx2) on the SD card |
| **Controllers** | The GamePad and up to four Wii Remotes |
| **To build** | A Linux PC, your game dump and your console's `otp.bin` ([details](#build-the-update)) |

## Install

1. [Build the update](#build-the-update). You get the folder `dist/WiiPartyU8`.
2. Copy that folder to `install/` on the SD card, so that you have `install/WiiPartyU8/title.tmd`.
3. Start **WUP Installer GX2** on the Wii U, select **WiiPartyU8** and install it **to the same place as the game** (USB or NAND).
4. Start Wii Party U as usual.

**To update,** install the newer package over the old one.

**To uninstall,** open *System Settings > Data Management* and delete the **update** of Wii Party U, not the game.

## How to play

1. Choose a board and then the number of players.
2. Players 1 to 4 pick their Miis and confirm. Then players 5 to 8 pick theirs.
3. Before each minigame, a box says who plays now and with which remote. Pass the remotes on and press A:

   ```
   Next up! Take your controllers:
   Wii Remote 1: Anna (5)
   Wii Remote 2: Ben (2)
   Wii Remote 3: Carla (7)
   Wii Remote 4: David (4)
   ```

4. The first group plays, then the second. The results of both groups are merged: the two winners take places 1 and 2, the two seconds take places 3 and 4, and so on. A coin decides who of the two comes first.

In a **1 vs Rivals** minigame the player meets three of the others, and all seven share the rivals' result.

## The boards

| Board | With 5 to 8 players |
|---|---|
| **Highway Rollers** | Places 1 and 2 roll 10 dice, 3 and 4 roll 7, 5 and 6 roll 4, 7 and 8 roll 2. |
| **The Balldozer** | Places 1 and 2 drop 4 balls, 3 and 4 drop 3, 5 and 6 drop 2, 7 and 8 drop 1. |
| **GamePad Island** | "Play for Progress" moves you 5, 3, 2 or 1 spaces, two places each. When more than two are on the rope bridge, the duel is between the current player and one other. |
| **Mii Fashion Plaza** | Players 1 to 4 pick their clothes together, then players 5 to 8. "Play to Steal" lets you choose between up to three rivals. |
| **Teammate Madness** | Two card tables of four take turns, and who sits where changes every round. The box also shows everybody's points. |

![Teammate Madness, one of the two tables](docs/images/teammate-madness.jpg)

## Status

Version 353. All five boards work with up to eight players, from the menu to the results screen.

| | Tested |
|---|---|
| **On a Wii U** | Version 336 has been installed and played. Version 353 changes only texts: some were too wide for their box, and in English and Italian the board list still said "1 to 4 players" for some boards. |
| **In the emulator (Cemu)** | Eight players, real minigames, up to the results screen: The Balldozer and Teammate Madness from the start, Highway Rollers and GamePad Island from partway through. On Mii Fashion Plaza, whole games ran with the minigames skipped, and with real minigames up to round 4. |

### Known limits

- The results screen shows only the best four.
- On some cards and in the turn order strip, players 5 to 8 have the colours of players 1 to 4.
- Two players can choose the same Mii.
- Only the five TV boards take eight players. The House Party, GamePad Party and Minigames modes are unchanged.

## Problems?

**Error 160-0101 or 150-3033 when the game starts**<br>
The package does not match the game. Check that `tools/pack_update.py` reports only `ok` lines, and that you built it from a dump of the version you have installed.

**The menu still offers only four players**<br>
The update is probably on another drive than the game. Delete it and install it where the game is.

**Can everybody have their own remote?**<br>
No. The game handles four Wii Remotes, so players 5 to 8 share them with players 1 to 4.

**Do CPU players work?**<br>
Yes. Empty places become CPU players, except on GamePad Island, which never has any.

**Is my save data safe?**<br>
No trouble with it has come up, and the update uses the game's normal save data. Make a backup anyway if it matters to you.

**Does it run in Cemu?**<br>
Yes. Add `--unpack <mlc01>/usr/title/0005000e/10137e00` when you pack the update. Cemu itself can sometimes freeze in this game, with four players too.

## Build the update

You need Linux with `clang`, `llvm`, Python 3, Java and a bold font such as Liberation Sans, plus:

- **your game dump:** a folder with `code`, `content` and `meta`, including `code/title.fst`
- **`otp.bin` of your console**, from its [NAND backup](https://wiiu.hacks.guide/aroma/nand-backup.html)
- **`NUSPacker.jar`**, built from [nuspacker](https://github.com/ihaveamac/nuspacker)

```bash
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements.txt

./build.sh /path/to/dump

python3 tools/pack_update.py \
  --game /path/to/dump \
  --otp /path/to/otp.bin \
  --nuspacker /path/to/NUSPacker.jar
```

`build.sh` takes about 15 seconds. It first checks that your dump is the right version, and it never writes to it. The package ends up in `dist/WiiPartyU8`; move an older one away first.

## How it works

The patches are small C files. `tools/rplpatch.py` adds the compiled code to the game's own program files and redirects single functions to it. The game still believes that four people play a minigame; the patch decides which four, and puts the results together afterwards.

- [How it works](docs/HOW_IT_WORKS.md): the groups, the patch format and what each board needed
- [Development](docs/DEVELOPMENT.md): tests, texts, test flags and what the console checks in a package

| Folder | Content |
|---|---|
| `src/` | The patches: `*_8p.c` is new code, `*_8p.edit` lists changed instructions |
| `tools/` | Patcher, packer, checks and the generators for outfits and digits |
| `docs/` | Documentation and pictures |

## Credits

- [Aroma](https://github.com/wiiu-env/Aroma), [WUP Installer GX2](https://github.com/Fangal-Airbag/wup-installer-gx2) and [nuspacker](https://github.com/ihaveamac/nuspacker), which make installing this possible
- [Cemu](https://github.com/cemu-project/Cemu), used for nearly all of the testing

## License

[GPL-3.0](LICENSE). It covers the patches, tools and documents in this repository, not Wii Party U itself, its screenshots or the package you build.

## Legal

This is an unofficial fan project, not connected to or approved by Nintendo. Wii Party U, Wii U and Mii are trademarks of Nintendo. The screenshots show the running game and belong to their owners.
