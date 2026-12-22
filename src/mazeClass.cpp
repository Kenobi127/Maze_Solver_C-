//mazeClass.cpp
#include "mazeClass.h"
#include <limits>

MazeClass::MazeClass(){
  height = 0;
  width = 0;
}

bool MazeClass::ReadMaze(const string& fileName){
  char character;
  ifstream fileIn(fileName);
  if(!fileIn){
    cerr << "Error: could not open " << fileName << ". Run the program from the project folder." << endl;
    return false;
  }
  //read the height, width, entrance and exit from the file
  if(!(fileIn  >> height >> width >> entrance.row >> entrance.col >> exit.row >> exit.col)){
    cerr << "Error: " << fileName << " must start with the size, the entrance and the exit" << endl;
    return false;
  }
  if(!InMaze(entrance) || !InMaze(exit)){
    cerr << "Error: the entrance or the exit of " << fileName << " is outside of the maze" << endl;
    return false;
  }

  //2D vector with height rows and width columns
  maze.resize(height, vector<SquareType>(width, Wall));

  fileIn.ignore(numeric_limits<streamsize>::max(), '\n');
  fileIn >> noskipws;
  //fill the 2D array with the correct SquareType
  for(int y=0; y<height; y++){
    for(int x=0; x<width; x++){
      if(!(fileIn >> character) || character=='\n'){
        cerr << "Error: row " << y+1 << " of " << fileName << " is too short" << endl;
        return false;
      }
      if(character=='*'){
        maze[y][x] = Wall;
      }
      else{
        maze[y][x] = Clear;
      }      
    }
    fileIn.ignore(100, '\n');
  }
  return true;
}

void MazeClass::DisplayMaze(){
  cout << setw((width/2)+2) << setfill('-') << "MAZE" << setw((width/2)-2) << setfill('-') << '-' << endl;
  for(int y=0; y<height; y++){
    for(int x=0; x<width; x++){
      if(maze[y][x] == Wall){
        cout << '*';
      }
      else if(maze[y][x] == Clear){
        cout << ' ';
      }      
      else if(maze[y][x] == Visited){
        cout << 'v';
      }    
      else if(maze[y][x] == Path){
        cout << 'p';
      }     
    }
    cout << endl;
  }
  cout << endl;
}

void MazeClass::ClearMaze(){
  for(int y=0; y<height; y++){
    for(int x=0; x<width; x++){
      if(maze[y][x] == Path || maze[y][x] == Visited){
        maze[y][x] = Clear;
      }
    }
  }
}

bool MazeClass::IsWall(coordinate pos) const{
  return (maze[pos.row][pos.col] == Wall);
}

bool MazeClass::IsClear(coordinate pos) const{
  return (maze[pos.row][pos.col] == Clear);
}

bool MazeClass::IsPath(coordinate pos) const{
  return (maze[pos.row][pos.col] == Path);
}

bool MazeClass::IsVisited(coordinate pos) const{
  return (maze[pos.row][pos.col] == Visited);
}

bool MazeClass::IsExit(coordinate pos) const{
  return (pos.row == exit.row && pos.col == exit.col);
}

bool MazeClass::InMaze(coordinate pos) const{
  return (pos.row >= 0 && pos.row < height && pos.col >= 0 && pos.col < width);
}

void MazeClass::MarkPath(coordinate pos){
  maze[pos.row][pos.col] = Path;
}

void MazeClass::MarkVisited(coordinate pos){
  maze[pos.row][pos.col] = Visited;
}

coordinate MazeClass::GetEntrance() const{
  return entrance;
}
