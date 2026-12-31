# so_long

**My first game in C. A distant cousin of Pac-Man.**

42 Urduliz · April 2023 · Solo · C, MiniLibX

![The game: a maze with walls, a yellow player and three blue enemies](.github/cover.webp)

## The brief

A two-dimensional game in C, with a library that only knows how to open a window and paint on it. The map is read from a text file,
and if it is wrong the program has to say so, not break.

```
111111111
1P0C000E1     P player · C item · X enemy
10000X001     E exit · 1 wall · 0 floor
111111111
```

## Can this map be won?

The nicest part cannot be seen while playing. Before opening the window, the program checks that the map *has a solution*. It copies
the map and floods it from the player, as if pouring water: if an item is still dry at the end, the map cannot be won and it is
rejected.

## The twist

The brief only asks for enemies as an extra. I added them and turned them around: once you have picked everything up, the exit
opens, they get scared and you can eat them.

## What I have fixed since

Enemies moved as fast as the computer, which is impossible on a modern one, and the game could not be closed with Escape at the end.
Both are fixed, along with several memory leaks.

## Try it

It compiles and opens in its own window on the three systems. Only once, install what it needs:

| System | What you need |
|---|---|
| Linux | `sudo apt install build-essential git libx11-dev libxext-dev` on Debian or Ubuntu |
| Windows 10 or 11 | `wsl --install` in PowerShell and restart. Then open Ubuntu and do the same as on Linux |
| macOS | `xcode-select --install`, and [XQuartz](https://www.xquartz.org), which adds the windows of X11. Log out and in again after installing it |

And then:

```bash
git clone https://github.com/enekomb/so_long.git
cd so_long
make
./so_long maps/small.ber
```

Move with the arrows or with `W` `A` `S` `D`. `Esc` closes the game.

`maps/` has more of them, and you can write your own. Each square is 32 pixels, so `large.ber` and `very_large.ber` need a very big
screen. `make test` checks that every kind of wrong map is refused with its reason.

## The code

```
main.c       Loads the map, opens the window and starts the loop
so_long.h    Types and functions shared by all the files
map/         Reads the file and checks its shape, its content and the way out
game/        Player, enemies, drawing and window
libft/       Strings, memory and files: 42 does not allow the standard ones
maps/        From tiny to very large
textures/    Pictures of 32 × 32
test/        Wrong maps that the program has to refuse
mlx_linux/   MiniLibX, the graphics library of 42
```

---

After handing it in I have gone over it with the help of AI (Claude Code). If you are at 42, read it to understand it, but write your own: that is what the project is for.

MiniLibX, in `mlx_linux/`, belongs to 42 and has [its own licence](mlx_linux/LICENSE).

[MIT](LICENSE) · Eneko Muñoz Bordona
