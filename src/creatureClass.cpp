//creatureClass.cpp
#include "creatureClass.h"

CreatureClass::CreatureClass(){}

CreatureClass::~CreatureClass(){}

void CreatureClass::MoveUp(){
  pos.row--;
}

void CreatureClass::MoveDown(){
  pos.row++;
}

void CreatureClass::MoveLeft(){
  pos.col--;
}

void CreatureClass::MoveRight(){
  pos.col++;
}

void CreatureClass::AssignLocation(coordinate newPos){
  pos = newPos;
}

coordinate CreatureClass::ReportLocation() const{
  return pos;
}
