# TerminalSnake

A small Snake game that runs in the terminal, written in C. Built in an afternoon
for fun, kept tidy afterwards.

![TerminalSnake](screenshots/screenshot.png)

## Gameplay

- Move with **W A S D**.
- Eat the `$` apples to grow. Each apple grows the snake by one segment.
- The game ends if you hit a wall or your own body.
- Fill the whole board to win.
- Press **Esc** to quit.

The score is the number of apples eaten.

## Build and run

Runs on macOS and Linux (it uses `termios` for raw terminal input, so it is not
built for native Windows). Requires a C compiler and `make`.

```sh
make
./snake
```

`make clean` removes the object files, `make fclean` also removes the binary,
and `make re` rebuilds from scratch.

Built with `-Wall -Wextra -Werror`, compiles with zero warnings.

> **Tip.** Terminal cells are taller than they are wide, so the board looks
> stretched by default. Tweaking your terminal settings (line height or cell
> spacing) so the cells are roughly square makes the map look square and the
> game much nicer to play.

## How it works

The board is a flat `char` buffer indexed by `y * width + x`, with helpers in
[1darray.c](1darray.c) to convert between coordinates and indices. The snake is
stored as an array of board indices, oldest segment first, so moving is a shift
of the array with the new head appended and the tail cleared (unless the snake
just grew).

- [termios.c](termios.c) puts the terminal into raw mode so keys are read without
  waiting for Enter, and restores it on exit.
- [game_loop.c](game_loop.c) reads input without blocking, spawns apples on a
  random free cell, and drives the fixed-timestep loop.
- [movements.c](movements.c) computes the next head position, checks wall and
  self collisions, and handles growth.
- [render.c](render.c) draws the framed board each tick.

## Layout

```
1darray.c     coordinate and index helpers
termios.c     raw terminal mode
init.c        board and snake setup
movements.c   direction, collisions, growth
game_loop.c   input and main loop
render.c      drawing
main.c        wiring
snake.h       types and settings
```

Board size, starting length, and speed live in `enum e_settings` in
[snake.h](snake.h).

## License

MIT, see [LICENSE](LICENSE).
