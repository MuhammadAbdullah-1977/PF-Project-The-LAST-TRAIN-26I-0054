#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

    // Function to handle the player movement
    bool handleMoveCommand(int f, int r) 
    {
        // check whether the destination is valid
        if(!validRoom(f, r))
        {
            return false;
        }

        char type = isDirectlyConnected(playerFloor, playerRoom, f, r);

        if(!canTraverse(type)) 
        {
            return false;
        }
        // Deduct an emergency trip if using an unrepaired lift
        if(type == '2' && !objectives[O_FUSE]) 
        {
            trips--;
        }
        // DEduct energy and time based on the connection type
        if(type == '1' || type == '2') 
        {
            applyResourceDelta(-4,-3);
        }
        else if(type == 'W') 
        {
            applyResourceDelta(-3,-2);
        }
        else 
        {
            applyResourceDelta(-2,-1);
        }

        playerFloor = f;
        playerRoom = r;
        
        return true;
}

     // Fuunction to handle room inspection 
    bool handleInspectCommand() 
    {
        applyResourceDelta(-1,-1);

        // Clue items and their corresponding objectives
        const int items[3]={CLUE4,CLUE2,CLUE7};
        const int flags[3]={O_CLUE4,O_CLUE2,O_CLUE7};

        // Check for the clues in the current room
        for(int i=0; i<3; i++) 
        {
            if(entityFloor[items[i]] == playerFloor && entityRoom[items[i]] == playerRoom)
            {
                objectives[flags[i]] = true;
            }
        }

        renderRoomDetails();
        
        return true;
}

     // Function to handle item collection
    bool handleCollectCommand(int item) 
    {
        if(item < 0 || item >= ITEMS || remaining[item] == 0 || entityFloor[item]!=playerFloor || entityRoom[item]!=playerRoom) 
        {
            return false;
        }
        // Prevent collection of fixed objects
        if(item == CLUE4 || item == CLUE2 || item == CLUE7 || item == CAT || item == PASSENGER || item == PANEL) 
        {
            return false;
        }
        if(item == TRAINKEY && !objectives[O_CABINET]) 
        {
            return false;
        }
        if(inventory[item]) 
        {
            return false;
        }
        // Apply Special effects for resource items
        if(item==PACK) 
        {
            applyResourceDelta(25,0);
        }
        else if(item == TOOLKIT) 
        {
            applyResourceDelta(15,0);
        }
        else if(item == TOKEN) 
        {
            applyResourceDelta(0,15);
        }
        // Collect regular inventory items
        else 
        {
            applyResourceDelta(-1,-1);

            inventory[item]=true;
           // Update the corresponding objectives
            if(item == MASTER) 
            {
                objectives[O_MASTER]=true;
            }
            if(item == FUSE) 
            {
                objectives[O_FUSE_FOUND]=true;
            }
            if(item == PASS) 
            {
                objectives[O_PASS]=true;
            }
            if(item == TRAINKEY) 
            {
                objectives[O_TRAINKEY]=true;
            }
            if(item == CARRIER) 
            {
                objectives[O_CARRIER]=true;
            }
    }
    remaining[item]--;
    return true;
}

       // Function to run the main game simulation
       void runSimulation() 
    {
        printHelp();
        renderDashboard();
        string line;

        // continue until the player wins or loses 
         while(!objectives[O_WIN] && !objectives[O_FAIL]) 
        {
            cout << "> ";

        // handle end of input 
            if(!getline(cin,line)) 
            {
                cout << (saveGameStateToFile("out/savegame.txt")?"Input ended: saved and paused.\n":"Autosave failed.\n");
                return;
            }
            // Ignore empty lines and comments
            if(line.empty() || line[0] == '#') 
            {
                continue;
            }
            // Reject the exact command that exceeds the maximum length
            if(line.size() > 120) 
            {
                cout<<"Rejected: command too long.\n";
                continue;
            }
            // Read the command and its arguments
            istringstream input(line);
            string command;
            string arg;
            string extra;

            input >> command;

            // Identify commands that require an argument
            bool needsArg = command == "move" || command == "collect" || command == "use" || command == "unlock";
            if(needsArg) 
            {
                input >> arg;
            }
            // Check for missing or extra arguments
            if((needsArg && arg.empty()) || (input >> extra)) 
            {
                cout << "Rejected: syntax. No cost.\n";
                continue;
            }
            // Handle the quit command
            if(command == "quit") 
            {
                cout << (saveGameStateToFile("out/savegame.txt")?"Saved. Paused.\n":"Save failed.\n");
                return;
            }
            // Handle save and load commands
            if(command == "save" || command == "load") 
            {
                bool ok = command == "save"?saveGameStateToFile("out/savegame.txt"):loadGameStateFromFile("out/savegame.txt");
                cout << (ok?"OK.\n":"File rejected/unavailable; state unchanged.\n");
                renderDashboard();
                continue;
            }
            if(command == "status") 
            {
                renderDashboard();
                continue;
            }
            if(command == "map") 
            {
                renderAsciiBuilding();
                continue;
            }
            if(command == "objectives") 
            {
                renderObjectivesChecklist();
                continue;
            }
            if(command == "help") 
            {
                printHelp();
                continue;
            }
            int oldE=energy;
            int oldT=timeLeft;
            
            int action = 0;
            bool ok=false;

            // Process the requested game command
            if(command == "move") 
            {
                int f = 0;
                int r = 0;
                action=1;
                
                if(parseRoom(arg.c_str(), f, r)) 
                {
                    ok = handleMoveCommand(f, r);
                }
            }
                else if(command == "inspect") 
                {
                    action = 2;
                    ok=handleInspectCommand();
                }
            else if(command == "collect") 
            {
                action = 3;
                ok=handleCollectCommand(findItem(arg.c_str()));
            }
            else if(command == "use") 
            {
                action = 4;
                ok=handleUseCommand(findItem(arg.c_str()));
            }
            else if(command == "unlock") 
            {
                action = 5;
                ok=handleUnlockCabinetCommand(arg.c_str());
            }
            else if(command == "board") 
            {
                action = 6;
                ok=prepareTrain();
            }

            // Record Successful action
            if(ok) 
            {
                recordAction(action,oldE,oldT);
                cout << "Accepted.\n";
            }
            else 
            {
                cout << "Rejected: check location, connection, item or prerequisites. No cost.\n";
            }
            renderDashboard();
        }
        

        // Display the final game result
        cout << (objectives[O_WIN]?"VICTORY!\n":"DEFEAT: Energy or Time exhausted.\n");
        
        // Display the final objectives checklist
        renderObjectivesChecklist();

         // Save the final game state
         if(!saveGameStateToFile("out/savegame.txt")) 
         {
            cerr << "Final save failed.\n";
         }
         // Generate the final game summary report
        if(!writeGameSummaryReport("out/game_summary.txt")) 
        {
            cerr << "Report write failed.\n";
        }
}

