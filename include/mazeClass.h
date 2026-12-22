//mazeClass.h
#ifndef MAZECLASS_H
#define MAZECLASS_H

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// Represents a position within the maze.
struct coordinate{
  int row = 0;
  int col = 0;
};

// Types of squares that can appear in the maze.
enum SquareType {Wall, Clear, Visited, Path};

// Represents and manages the maze used by the creature.
class MazeClass{
public:
  MazeClass();
  
  // Read a maze layout from a data file (returns false if the file is not valid).
  bool ReadMaze(const string&);
  // Display the current state of the maze.
  void DisplayMaze();
  // Reset visited and path squares to clear.
  void ClearMaze();

  // Check the type or location of a square.
  bool IsWall(coordinate) const;
  bool IsClear(coordinate) const;
  bool IsPath(coordinate) const;
  bool IsVisited(coordinate) const;
  bool IsExit(coordinate) const;
  bool InMaze(coordinate) const;

  // Mark a square as part of the path or as visited.
  void MarkPath(coordinate);
  void MarkVisited(coordinate);
  // Return the maze entrance.
  coordinate GetEntrance() const;

private:
  vector<vector<SquareType>> maze;
  coordinate entrance, exit;
  int height, width;
};

#endif