# Maze Solver

A C++ program I wrote for a university course. It reads three mazes from files
and a creature looks for the exit of each one, using recursion and backtracking.
The maze is drawn in the terminal while the creature moves.

## How it works

- **The maze** is read from a file in `data/` and stored in a 2D `vector`. Each
  square is a wall, clear, part of the path, or visited.
- **The creature** only knows its position. It starts at the entrance and moves
  one square at a time.
- **The search** decides where the creature goes. You can choose between two.

### Recursive (`GoNorth`, `GoSouth`, `GoEast`, `GoWest`)

There is one function for each direction, and they call each other:

1. If the next square in that direction is clear, move there and mark it as part
   of the path. If not, return.
2. If that square is the exit, stop (path found).
3. If not, keep going in the same direction.
4. If that doesn't find the exit, try the two sides in a random order.
5. If nothing worked, mark the square as visited and go back (backtrack).

### Random (`GoRandom`)

It saves the moves in a stack:

1. Look for the clear squares around the creature.
2. If there are any, go to a random one, mark it as part of the path and push the
   direction to the stack.
3. If there are none, mark the square as visited, pop the last direction and go
   the opposite way (backtrack).
4. Stop at the exit (path found), or when the stack is empty and there is nowhere
   to go (no path).

At the end, the stack holds the directions from the entrance to the exit, and the
program prints them.

Both searches find *a* path, but not necessarily the shortest one.

## Example output

This is the first maze solved with the recursive search. `*` is a wall, `p` is the
path and `v` is a visited square that didn't lead to the exit:

```
--------MAZE--------
******************p*
*     *vvvvvv*****p*
* *****v***vvvvvvvp*
* *****v*****vvv**p*
* *vvvvvvvvvvvvv* p*
* *******vv*ppppppp*
************p*******

The creature found the exit!
```

The second maze has no path to the exit, so the program says it.

## Building and running

You need `g++` and `make`. On Windows I used MinGW. `make` compiles the program
and `make clean` deletes the compiled files.

| | Windows | Linux/macOS |
|---|---------|-------------|
| Compile | `make` | `make` |
| Run | `.\mazeSolver.exe` | `./mazeSolver` |
| Clean | `make clean` | `make clean` |

Run it from the project folder, because it looks for the files in `data/`.

When it starts, the program asks which search to use:

```
Choose the search:
1. Recursive (goes straight until it finds a wall)
2. Random (goes to a random clear square)
Option:
```

To skip the question, write the search when running it: `./mazeSolver recursive` or
`./mazeSolver random`.

## Maze files

```
7 20      height and width
0 18      row and column of the entrance
6 12      row and column of the exit
```

After that comes the maze, where `*` is a wall and a space is a clear square.
Rows and columns start at 0.

## Project structure

```
include/
  mazeClass.h       the maze and its squares
  creatureClass.h   the creature and its position
src/
  main.cpp          the searches and the drawing
  mazeClass.cpp
  creatureClass.cpp
data/               the three mazes
```

## License

MIT
