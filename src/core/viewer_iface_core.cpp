#include "viewer_iface.h"
#include <iostream>
using namespace std;

// Function to Display the Player's Dash Board
void renderDashboard() 
{
    cout << "\nF" << playerFloor << "-R" << playerRoom << " | Energy " << energy << " | Time " << timeLeft << " | Score " << score << " | Emergency trips " << trips << "\nInventory:";
    
    bool empty=true;

    for(int i=0;i<ITEMS;i++) 
    {
        if(inventory[i]) 
        {
            cout<<' '<<names[i];
            empty=false;
        }
    }

    if(empty) 
    {
      cout<<" empty";
    }
      cout<<'\n';
}
   // Functions to Display the Details about the current room
    void renderRoomDetails() 
    {
        cout<<"Room contains:";
        for(int i=0;i<ITEMS;i++) 
        {
          if(entityFloor[i] == playerFloor && entityRoom[i] == playerRoom && remaining[i] >0)
          {
            cout <<' '<< names[i] << "("<< remaining[i] <<")";
          }
        }
            cout << "\nInspection reveals clues. Fixed objects cannot be picked up.\n";
}
     // Functions to Display the ASCII Building Map 
     void renderAsciiBuilding() 
     {
        for(int i=0;i<mapLines;i++) 
        {
            cout << mapText + i* MAP_COLS <<'\n';
        }
}
     // Functions to Display the objectives checklist
    void renderObjectivesChecklist() 
    {
        for(int i=0; i<OBJECTIVES; i++) 
        {
            if (objectives[i])
            {
              cout << "[x] ";
            }
            else
            {
              cout << "[ ] ";
            }

              cout << objectiveNames[i] << '\n';
        }
    }

     // Function to Display available Commands and Instructions

    void printHelp() 
    {
    cout << "Commands: move F3-R2, inspect, collect master, use fuse, unlock 427, board\n" <<"Information: status, map, objectives, help\nPersistence: save, load, quit (autosaves)\n"<<"Items: master pack toolkit fuse pass medkit card trainkey carrier token\n"<<"Item symbols also work. Use medkit at passenger, carrier at cat, fuse at panel.\n"<<"Keys/cards are checked automatically on movement. Invalid actions cost nothing.\n";
    }
