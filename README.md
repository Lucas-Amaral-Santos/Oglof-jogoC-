# Oglof's Revenge — a 2D ninja game in C

A 2D side-scrolling action game written in **C** with the **Allegro 4** game library.
You play a ninja on a quest for revenge: fight waves of henchmen, throw shurikens,
level up and face the boss.

Built in 2019 as a programming project during my Computer Science degree at Universidade Federal Fluminense (UFF).

## Gameplay

- **Story intro:** a four-panel comic about Nashor and his master, Oglof, sets up the revenge plot.
- **Champion select:** two ninjas with different trade-offs.
  - Tank: 200 HP and 300 energy (max 600), but walking and jumping cost much more energy.
  - Agile: 100 HP and 600 energy (max 1,000), with cheap movement.
- **Combat:** henchmen spawn with health scaled to your level. Shurikens deal damage, contact with enemies costs HP.
- **Progression:** defeated enemies give XP; you level up when XP passes 40 × your level, and enemies get stronger.
- **Boss fight**, a victory screen and a game-over screen when HP reaches zero.
- **Ranking:** each run (level, kills, remaining HP, final XP) is saved to `Textos/ranking.txt` and shown in the menu.

### Controls

| Key | Action |
| --- | --- |
| ← / → | Walk (uses energy) |
| ↑ | Jump (uses energy) |
| C | Throw a shuriken (30 energy, with cooldown) |
| Enter / T | Advance the story intro |
| Mouse | Menu and champion select |
| Esc | Quit |

## Technical highlights

- **Game loop at a fixed 60 ticks per second**, driven by an Allegro timer interrupt (`install_int_ex`).
- **Pixel-perfect collision:** bounding boxes are checked first, then only the overlapping area is scanned pixel by pixel, ignoring the magenta (255, 0, 255) transparency colour.
- **Simple physics:** gravity for the player, enemies and shurikens, with ground detection against a hitbox map.
- **Sprite animation** with separate left/right frames for the player, henchmen and boss.
- **Dynamic memory** for enemy waves (`cria_inimigos`, `inimigo_retira`) and **file I/O** for the ranking.
- Sound effects (WAV) and background music (MIDI).

## Repository layout

| Path | Contents |
| --- | --- |
| `Ninja_funçoes.c` | Beta 1.4: full game (menu, story, champion select, combat, boss, ranking) |
| `Oglof's Beta 1.4.cbp` | Code::Blocks project for Beta 1.4 |
| `bin/Debug/Oglof's Beta 1.4.exe` | Windows build of Beta 1.4 |
| `OGLOFS REVENGE DELTA/` | Earlier prototype (`Ninja.c`, `Ninja_funçoes.c`) with its own project and build |
| `Bitmaps/` | Sprites, backgrounds, intro comic and menu screens |
| `Sons/` | Sound effects and MIDI music |
| `Textos/` | Story text and saved ranking |

## How to run

**Windows (prebuilt):** open a terminal in the repository root and run

```bat
"bin\Debug\Oglof's Beta 1.4.exe"
```

The game loads `Bitmaps`, `Sons` and `Textos` relative to the current folder, so start it from the root
(double-clicking the .exe inside `bin\Debug` will not find the images). The Allegro DLL is included.

**Build from source:**

1. Install [Code::Blocks](https://www.codeblocks.org/) with MinGW and [Allegro 4.4.2](https://liballeg.org/old.html).
2. Open `Oglof's Beta 1.4.cbp`, check that the Allegro include and library paths point to your installation, and build.
3. Run from the repository root.

The game uses Windows-style paths (`Bitmaps\\...`), so it targets Windows.

## Tech stack

C · Allegro 4.4.2 · Code::Blocks · MinGW

## Author

**Lucas Amaral** — [GitHub](https://github.com/Lucas-Amaral-Santos) · [Portfolio](https://lucas-amaral-santos.github.io/portfolio)
