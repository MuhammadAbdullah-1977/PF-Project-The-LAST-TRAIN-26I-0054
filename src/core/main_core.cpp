#include "level.h"
#include "simulator.h"
#include "logger.h"
#include "util.h"
#include <iostream>
#include <string>
#include <filesystem>

using namespace std;

int main() 
{    
    // Create the output directory
    error_code error;
    filesystem :: create_directories("out",error);

    if(error) 
    {
        cerr << "Cannot create out directory.\n";
        return 1;
    }
    // Load the building map
    if(!loadBuildingMap("data/building.txt")) 
    {
        cerr << "Invalid/missing building map. Run from project root.\n";
        releaseMap();
        return 1;
    }
     // Load the initial game state
    if(!loadInitialState("data/initial-state.txt")) 
    {
        cerr << "Invalid/missing initial state.\n";
        releaseMap();
        return 1;
    }
        cout << "THE LAST TRAIN\nChoose a starting room (F1-R1 to F5-R4), or type resume.\n";

        string start;

        bool ready=false;

        // Ask the player to choose a starting room or resume the game
        while(getline(cin, start)) 
        {
            if(start == "resume") 
            {
                if(loadGameStateFromFile("out/savegame.txt")) 
                {
                    ready = true;
                    break;
                }
            }
        else if(parseRoom(start.c_str(),playerFloor,playerRoom) && validateStartingRoom(playerFloor,playerRoom)) 
        {
            ready=true;
            break;
        }
        cout<<"Invalid room or save file. Try again.\n";
         }

        if(ready) 
        {
            runSimulation();
        }

        // Release the allocated building map memory
        releaseMap();
        return ready ? 0 : 1;
}
