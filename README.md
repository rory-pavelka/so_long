# so_long

This project is a simple 2D game where a cat has to eat every mouse before exiting the map.

It teaches how to parse a map and how to use MiniLibX, a minimal windowing graphics library built on X-Window.

## Instructions

To clone the libft and mlx libraries, run
```
./setup.sh
```

To compile the program, run
```
make
```

To execute the program, run
```
./so_long *map*
```

## Sample usage

```
./so_long maps/map.ber
```
```
./so_long maps/minimal.ber
```
```
./so_long maps/very_long.ber
```

## Parsing

- Ensuring the map is a rectangle surrounded by walls
- Ensuring there is exactly one pleyer and one exit
- Ensuring the player can collect every collectable and reach the exit

## Execution

- Rendering the sprites correctly
- Updating every time a player moves
