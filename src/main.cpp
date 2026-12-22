/* 
 PROGRAMMER:       	Mateo Lopez Moncaleano
 Program Description:    
  This program creates a maze, a creature and make the creature find the exit of the maze from the entrance.
  The input of the program are the files: myMaze1.dat, myMaze2.dat, and myMaze3.dat.
  The output are the 3 mazes solved if they have a possible path to the exit.
  The program asks which search to use, but it can also be given when running it
  ("recursive" or "random"), then it doesn't ask.
*/ 

#include "mazeClass.h"
#include "creatureClass.h"

#include <iostream>
#include <vector>
#include <stack>
#include <cstdlib>
#include <ctime>
#include <unistd.h>

const string fileName1 = "data/myMaze1.dat";
const string fileName2 = "data/myMaze2.dat";
const string fileName3 = "data/myMaze3.dat";

enum directions{North, South, East, West};

void GoNorth(MazeClass &, CreatureClass &, bool &);
void GoSouth(MazeClass &, CreatureClass &, bool &);
void GoEast(MazeClass &, CreatureClass &, bool &);
void GoWest(MazeClass &, CreatureClass &, bool &);
void GoRandom(MazeClass &, CreatureClass &, stack<directions> &);
void ShowDirections(stack<directions> &);
void ShowFrame(MazeClass &);
string AskSearch();
void SolveMaze(MazeClass &, directions, string);

int main(int argc, char *argv[]) {
  MazeClass maze1, maze2, maze3; 
  string search;
  srand(time(0)); //random seed for the random function

  //if the search was given when running the program use it, else ask for it
  if(argc > 1){
    search = argv[1];
  }
  else{
    search = AskSearch();
  }
  if(search != "recursive" && search != "random"){
    cerr << "Error: unknown option " << search << ". Use recursive or random." << endl;
    return 1;
  }

  //read the mazes from the files
  if(!maze1.ReadMaze(fileName1) || !maze2.ReadMaze(fileName2) || !maze3.ReadMaze(fileName3)){
    return 1;
  }

  //solve each maze, starting in the direction that goes inside from its entrance
  SolveMaze(maze1, South, search);
  SolveMaze(maze2, West, search);
  SolveMaze(maze3, East, search);

  //show the 3 mazes solved
  maze1.DisplayMaze();
  maze2.DisplayMaze();
  maze3.DisplayMaze();

  cout << "Press enter to exit the program." << endl;
  cin.get();
  
  return 0;
}

//***************************************************************************C
//ask the user which search to use until the option is valid
string AskSearch(){
  string option;

  cout << "Choose the search:" << endl;
  cout << "1. Recursive (goes straight until it finds a wall)" << endl;
  cout << "2. Random (goes to a random clear square)" << endl;
  cout << "Option: ";
  while(getline(cin, option)){
    if(option == "1"){
      return "recursive";
    }
    else if(option == "2"){
      return "random";
    }
    cout << "Please type 1 or 2: ";
  }
  //there is no more input to read, so use recursive
  return "recursive";
}

//***************************************************************************C
//puts a creature in the entrance of the maze, makes it look for the exit, and
//says if it was found. first is the first direction for the recursive search
void SolveMaze(MazeClass &maze, directions first, string search){
  CreatureClass creature;
  bool success = false;

  creature.AssignLocation(maze.GetEntrance());
  maze.MarkPath(creature.ReportLocation());

  if(search == "random"){
    stack<directions> path;
    GoRandom(maze, creature, path);
    success = maze.IsExit(creature.ReportLocation());
    ShowFrame(maze);
    if(success){
      ShowDirections(path);
    }
  }
  else{
    if(first == North) GoNorth(maze, creature, success);
    else if(first == South) GoSouth(maze, creature, success);
    else if(first == East) GoEast(maze, creature, success);
    else GoWest(maze, creature, success);
    ShowFrame(maze);
  }

  if(success){
    cout << "The creature found the exit!" << endl;
  }
  else{
    cout << "This maze has no path to the exit." << endl;
  }
  cout << "Press enter to continue." << endl;
  cin.get();
}

//***************************************************************************C
void GoNorth(MazeClass &maze, CreatureClass &creature, bool &success){
  //make 5 positions: 1 current and 4 possible
  coordinate curPos = creature.ReportLocation();
  coordinate north = curPos, south = curPos, east = curPos, west = curPos;
  north.row--;
  south.row++;
  east.col++;
  west.col--;

  //if the spot is clear, in maze and is not visited then move that way and mark path
  if(maze.InMaze(north) && maze.IsClear(north) && !maze.IsVisited(north)){
    creature.MoveUp();
    maze.MarkPath(north);
    ShowFrame(maze);

    //if it is exit, set bool to true and thats it, else call recursion
    if(maze.IsExit(north)){
      success = true;
    }
    else{
      GoNorth(maze, creature, success);
      //if not success, go to 1 of 2 random directions
      if(!success){
        //direction 1
        if(rand()%2==1){
          GoEast(maze, creature, success);
          //if not success then go to the last possible direction
          if(!success){
            GoWest(maze, creature, success);
            //if not success mark visited and backtrack
            if(!success){
              maze.MarkVisited(north);
              creature.MoveDown();
              ShowFrame(maze);
            }
          }
        }
        //direction 2, same logic than direction 1
        else{
          GoWest(maze, creature, success);
          if(!success){
            GoEast(maze, creature, success);
            if(!success){
              maze.MarkVisited(north);
              creature.MoveDown();
              ShowFrame(maze);
            }
          }
        }
      }
    }
  }
  else
    success = false; //if spot was not available then return false
  }

//***************************************************************************C
//same logic of go north, but focused on south
void GoSouth(MazeClass &maze, CreatureClass &creature, bool &success){
  coordinate curPos = creature.ReportLocation();
  coordinate north = curPos, south = curPos, east = curPos, west = curPos;
  north.row--;
  south.row++;
  east.col++;
  west.col--;

  if(maze.InMaze(south) && maze.IsClear(south) && !maze.IsVisited(south)){
    creature.MoveDown();
    maze.MarkPath(south);
    ShowFrame(maze);
    
    if(maze.IsExit(south)){
      success = true;
    }
    else{
      GoSouth(maze, creature, success);
      if(!success){
        if(rand()%2==1){
          GoEast(maze, creature, success);
          if(!success){
            GoWest(maze, creature, success);
            if(!success){
              maze.MarkVisited(south);
              creature.MoveUp();
              ShowFrame(maze);
            }
          }
        }
        else{
          GoWest(maze, creature, success);
          if(!success){
            GoEast(maze, creature, success);
            if(!success){
              maze.MarkVisited(south);
              creature.MoveUp();
              ShowFrame(maze);
            }
          }
        }
      }
    }
  }
  else
    success = false;
}

//***************************************************************************C
//same logic of go north, but focused on east
void GoEast(MazeClass &maze, CreatureClass &creature, bool &success){
  coordinate curPos = creature.ReportLocation();
  coordinate north = curPos, south = curPos, east = curPos, west = curPos;
  north.row--;
  south.row++;
  east.col++;
  west.col--;

  if(maze.InMaze(east) && maze.IsClear(east) && !maze.IsVisited(east)){
    creature.MoveRight();
    maze.MarkPath(east);
    ShowFrame(maze);
    
    if(maze.IsExit(east)){
      success = true;
    }
    else{
      GoEast(maze, creature, success);
      if(!success){
        if(rand()%2==1){
          GoNorth(maze, creature, success);
          if(!success){
            GoSouth(maze, creature, success);
            if(!success){
              maze.MarkVisited(east);
              creature.MoveLeft();
              ShowFrame(maze);
            }
          }
        }
        else{
          GoSouth(maze, creature, success);
          if(!success){
            GoNorth(maze, creature, success);
            if(!success){
              maze.MarkVisited(east);
              creature.MoveLeft();
              ShowFrame(maze);
            }
          }
        }
      }
    }
  }
  else
    success = false;
}

//***************************************************************************C
//same logic of go north, but focused on west
void GoWest(MazeClass &maze, CreatureClass &creature, bool &success){
  coordinate curPos = creature.ReportLocation();
  coordinate north = curPos, south = curPos, east = curPos, west = curPos;
  north.row--;
  south.row++;
  east.col++;
  west.col--;

  if(maze.InMaze(west) && maze.IsClear(west) && !maze.IsVisited(west)){
    creature.MoveLeft();
    maze.MarkPath(west);
    ShowFrame(maze);
    
    if(maze.IsExit(west)){
      success = true;
    }
    else{
      GoWest(maze, creature, success);
      if(!success){
        if(rand()%2==1){
          GoNorth(maze, creature, success);
          if(!success){
            GoSouth(maze, creature, success);
            if(!success){
              maze.MarkVisited(west);
              creature.MoveRight();
              ShowFrame(maze);
            }
          }
        }
        else{
          GoSouth(maze, creature, success);
          if(!success){
            GoNorth(maze, creature, success);
            if(!success){
              maze.MarkVisited(west);
              creature.MoveRight();
              ShowFrame(maze);
            }
          }
        }
      }
    }
  }
  else
    success = false;
}

//***************************************************************************C
//recursive function that goes randomly to one of the clear paths and stores the
//final path in the stack. The stack has to be EMPTY to initially call the function.
void GoRandom(MazeClass &maze, CreatureClass &creature, stack<directions> &lastDir){ 
  vector<directions> avail;
  int random;
  coordinate curPos = creature.ReportLocation();
  coordinate north = curPos, south = curPos, east = curPos, west = curPos;
  north.row--;
  south.row++;
  east.col++;
  west.col--;
  
  ShowFrame(maze);

  //push the Clear directions to the vector
  if(maze.InMaze(north) && maze.IsClear(north)) avail.push_back(North);  
  if(maze.InMaze(south) && maze.IsClear(south)) avail.push_back(South);
  if(maze.InMaze(east) && maze.IsClear(east)) avail.push_back(East);
  if(maze.InMaze(west) && maze.IsClear(west)) avail.push_back(West);

  //if avail vector is empty then backtrack
  if(avail.empty()){
    maze.MarkVisited(curPos);

    //if there is no last direction then is over
    if(lastDir.empty()) return;
    //else go to the opposite direction of lastDir stack for backtracking
    else if(lastDir.top() == North) creature.MoveDown();
    else if(lastDir.top() == South) creature.MoveUp();
    else if(lastDir.top() == East) creature.MoveLeft();
    else if(lastDir.top() == West) creature.MoveRight();

    //pop that last direction used and call recursion again
    lastDir.pop();
    GoRandom(maze, creature, lastDir);
  }
  else{
    random = rand()%avail.size();
    
    //check what is the random Clear direction to go. Push 
    //that direction to the lastDir stack, then go in that 
    //direction, and then mark path.
    if(avail[random] == North){
      lastDir.push(North);
      creature.MoveUp();
      maze.MarkPath(north);
    }
    else if(avail[random] == South){
      lastDir.push(South);
      creature.MoveDown();
      maze.MarkPath(south);
    }
    else if(avail[random] == East){
      lastDir.push(East);
      creature.MoveRight();
      maze.MarkPath(east);
    }
    else if(avail[random] == West){
      lastDir.push(West);
      creature.MoveLeft();
      maze.MarkPath(west);
    }

    //check new direction and if is not exit then call recursion
    curPos = creature.ReportLocation();
    if(!maze.IsExit(curPos)){
        GoRandom(maze, creature, lastDir);
    }
  }
 }

//***************************************************************************C
//function that prints and empties the stack of directions
void ShowDirections(stack<directions> &backDirections){
  stack<directions> directions;

  //make the stack backwards
  while(!backDirections.empty()){
    directions.push(backDirections.top());
    backDirections.pop();
  }
  
  cout << "Directions taken:" << endl;

  //display the path
  while(!directions.empty()){
    if(directions.top() == North){
      cout << "North" << endl;
    }
    else if(directions.top() == South){
      cout << "South" << endl;
    }
    else if(directions.top() == East){
      cout << "East" << endl;
    }
    else if(directions.top() == West){
      cout << "West" << endl;
    }
    directions.pop();
  }
  cout << endl;
}

void ShowFrame(MazeClass &maze){
  #ifdef _WIN32
  system("cls");
  #else
    system("clear");
  #endif
  maze.DisplayMaze();
  usleep(30000);
}