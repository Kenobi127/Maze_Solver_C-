//creatureClass.h

#ifndef CREATURECLASS_H
#define CREATURECLASS_H

#include "mazeClass.h"

// Represents the creature that moves through the maze.
// Stores its current position and provides movement functions.
class CreatureClass{
public:
  CreatureClass();
  ~CreatureClass();
  
  // Move the creature one position in the specified direction.
  void MoveUp();
  void MoveDown();
  void MoveLeft();
  void MoveRight();

  // Set and return the creature's current position.
  void AssignLocation(coordinate);
  coordinate ReportLocation() const;

private:
  coordinate pos;
};

#endif
