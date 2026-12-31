# RE4 Ultimate Mercenaries

[Español](README.es.md)

[![Wesker surrounded by enemies in the Hedge Maze](capturas/portada.jpg)](https://youtu.be/aYszTq_ms2Y)

A fan-made mod for **The Mercenaries** in Resident Evil 4 (2005, Steam). It adds maps, game modes, your own characters, and the tools to create them. It works with the original game and with the RE4 HD Project 1.1.

### [▶ Watch the trailer](https://youtu.be/aYszTq_ms2Y)

### [⬇ Download the latest version](https://github.com/truel538/RE4-Ultimate-Mercenaries/releases/latest)

Free, in English and Spanish. Get the `.zip` file, not "Source code".

## What it adds

- **4 maps**: The cabin, Graveyard, Gallery and Hedge Maze, built from areas of the story.
- **4 modes**: Competition, Weapon Race, Challenge and You Must Die.
- **Character creator**: model, weapons, stats, voices, music and menu pictures.
- **Map creator**: pick an area of the game, place enemies, clocks and items on a 3D view, and play it.
- **Records**, **photo mode** (F9) and controller support.
- English and Spanish.

## Screenshots

| | |
| --- | --- |
| ![The new modes in the main menu](capturas/menu.jpg)<br>The new modes in the main menu | ![Hedge Maze](capturas/laberinto.jpg)<br>Hedge Maze |
| ![Graveyard, in photo mode](capturas/cementerio.jpg)<br>Graveyard, in photo mode | ![Map creator](capturas/creador_de_mapas.jpg)<br>Map creator |

![The launcher](capturas/launcher.png)

## Requirements

- Resident Evil 4 (2005) on Steam, **version 1.0.6** (1.1.0 is not supported)
- [re4_tweaks](https://github.com/nipkownix/re4_tweaks) (already part of the HD Project)
- The **4GB patch** on `bio4.exe`, so the game can use more memory. If re4_tweaks offers to apply it, accept
- 64-bit Windows 10 or 11
- The story completed, so The Mercenaries is unlocked

## Install

Download the `.zip` file from the [latest release](https://github.com/truel538/RE4-Ultimate-Mercenaries/releases/latest), not "Source code". Extract it outside the game folder, open `RE4 Ultimate Mercenaries.exe` and click **Play**.

## No game files

This repository and the release contain no Capcom files and nothing from the HD Project. Each map ships as a small recipe (`receta.bin`) that says which parts to take from the player's own game. The launcher builds the map from it. The menu and map pictures (`foto.png`, `portada.jpg`) and the ones in `capturas/` are screenshots.

## Repository layout

| Folder | What it is |
| --- | --- |
| `mod/` | The mod itself: `X3DAudio1_7.dll`, 32-bit C++ without the standard library |
| `launcher/` | The launcher: 64-bit C++, Windows API only |
| `creador/` | Character and map creators: a local Python server and web pages |
| `creador/zonas/` | Turns an area of the story into a Mercenaries map |
| `mapas/` | The 4 maps, plus the menu signs in `_comun` |
| `recetas/` | Makes `receta.bin` from a finished map |
| `herramientas/`, `logo/` | Scripts that draw the menu signs and the icon, and trim the bundled Python |
| `paquete/` | Text files that go in the release |

Code comments are in Spanish.

## Build

On Linux with `clang`, `lld`, `llvm` and `node`:

```
./armar.sh path/to/embedded-python
```

The result is `salida/RE4 Ultimate Mercenaries`. The argument is a folder made with `herramientas/python_incluido.py` from the official Python 3.13 for Windows. Without it, everything is built except the bundled Python, which the creators need.

## Reporting a problem

Fill in the [bug report](https://github.com/truel538/RE4-Ultimate-Mercenaries/issues/new/choose). Attach the log: launcher, **Game** tab, **Log of the last session**.

## Credits

- nipkow and contributors, for [re4_tweaks](https://github.com/nipkownix/re4_tweaks)
- Albert and Cris, for the [RE4 HD Project](https://www.re4hd.com)
- Fonts and other components: [THIRD-PARTY.txt](THIRD-PARTY.txt)

Most of the code was written with the help of artificial intelligence (Claude).

## License

[MIT](LICENSE). Resident Evil 4 belongs to Capcom. This is an unofficial mod, not affiliated with or endorsed by Capcom.
