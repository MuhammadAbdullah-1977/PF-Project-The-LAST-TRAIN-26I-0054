#include "switches.h"
#include "physics.h"
#include <cstring>
using namespace std;

    // Function to Verify the cabinet unlocking code
    bool verifyCabinetCode(const char* code) 
    {
    return strcmp(code, "427") == 0 && objectives[O_CLUE4] && objectives[O_CLUE2] && objectives[O_CLUE7];
    }
    // Function to handle the cabinet unlocking command
    bool handleUnlockCabinetCommand(const char* code) 
    {
        if(playerFloor!=5 || playerRoom!=1 || objectives[O_CABINET] || !verifyCabinetCode(code)) 
        {
            return false;
        }

        applyResourceDelta(-1,-1);
        objectives[O_CABINET]=true;
        return true;
    }
     // Function to handle item usage 
    bool handleUseCommand(int item) 
    {
        // Check if the item is valid and available
        if(item < 0 || item >= ITEMS || !inventory[item]) 
        {
            return false;
        }
        // Use the fuse at the lift panel 
        if(item == FUSE && playerFloor == 3 && playerRoom == 4 && !objectives[O_FUSE]) 
        {
            objectives[O_FUSE] = true;
            objectives[O_LIFT]=true;
            inventory[FUSE]=false;
        }
        // Use the medkit to rescue the passenger
        else if(item == MEDKIT && playerFloor == 4 && playerRoom == 1 && !objectives[O_PASSENGER]) 
        {
            objectives[O_PASSENGER]=true;
            remaining[PASSENGER]=0;
        }
        // Use the carrier to secure the cat
        else if(item == CARRIER && playerFloor == 3 && playerRoom == 3 && !objectives[O_CAT]) 
        {
            objectives[O_CAT]=true;
            remaining[CAT]=0;
        }

        else
        {
            return false;
        }

        applyResourceDelta(-1,-1);
        return true;
    }

     // Function to prepare and board the train
    bool prepareTrain() 
    {
        if(playerFloor!=5 || playerRoom!=2 || !inventory[TRAINKEY] || !objectives[O_PASSENGER] || !objectives[O_CAT] || !objectives[O_FUSE] || !objectives[O_PASS] || objectives[O_TRAIN]) 
        {
            return false;
        }
        // Deduct energy and time for preparing the train
        applyResourceDelta(-1,-1);

        // Check if the player has enough resources
        if(energy > 0 && timeLeft > 0) 
        {
            objectives[O_TRAIN] = true;
            objectives[O_WIN]=true;
        }
    return true;
}
