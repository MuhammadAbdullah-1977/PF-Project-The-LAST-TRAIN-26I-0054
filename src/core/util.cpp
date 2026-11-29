#include "util.h"
#include <cstring>
#include <cstdio>
using namespace std;

int playerFloor=1;
int playerRoom=1;
int energy=100;
int timeLeft=50;
int score=0;
int trips=3;
int auditCount=0;

   // Global Inventory and Objective arrays
    bool inventory[ITEMS]={};
    bool objectives[OBJECTIVES]={};

    int remaining[ITEMS]={};
    int entityFloor[ITEMS]={};
    int entityRoom[ITEMS]={};

    // Building Navigation Variables
    char horizontal[FLOORS][ROOMS-1]={};

    bool stairs[FLOORS-1]={};
    bool lift1Available=false;
    bool lift2Available=false;

    //Audit and Map Variables
    int audit[MAX_AUDIT][8]={};

    char* mapText = nullptr;
    int mapLines=0;

    // Item Symbols
    const char symbols[ITEMS] = {'<',')','\\','4','*','~',';','(','!','%','$','2','7','^','@','&'};
    // Item names
    const char* names[ITEMS] = {"master","pack","toolkit","clue4","fuse","cat","panel","pass","passenger","medkit","card","clue2","clue7","trainkey","carrier","token"};
    // Objective names
    const char* objectiveNames[OBJECTIVES] = {"Master Key collected","Clue 4 found","Clue 2 found","Clue 7 found","Cabinet unlocked","Train Key collected","Fuse collected","Fuse installed","Lift Pass collected","Lift 2 repaired","Passenger rescued","Cat Carrier collected","Cat secured","Train prepared and boarded","Mission won","Mission failed"};
    
    // Function to restrict an integer within a specified range
    int clampInt(int value, int low, int high) 
    {
     if(value<low) 
     {
        return low;
     }

    if(value>high) 
    {
        return high;
    }
    return value;
    }

    // Function to check if a floor and room are valid
    bool validRoom(int f, int r) 
    {
        return f >= 1 && f <= FLOORS && r >= 1 && r <=ROOMS;
    }
    // Function to Parse a room location
    bool parseRoom(const char* text, int& f, int& r) 
    {
    // Check the Five-Character room format
    if(strlen(text)!=5 || text[0]!= 'F' || text[2]!= '-' || text[3]!= 'R')
    {
         return false;
    }

    int nf = text[1]-'0';
    int nr = text[4]-'0';

    if(!validRoom(nf,nr))
    { 
        return false;
    }

    f=nf; 
    r=nr; 
    
    return true;
    }

    // Function to Find an item by its name
    int findItem(const char* word) 
    {
      for(int i=0; i<ITEMS; i++)
      {
        if(strcmp(word, names[i]) == 0 || (word[0] == symbols[i] && word[1] == '\0')) 
        {
            return i;
        }
      }
    return -1;
}

    // Function to reset the game state
    void resetState() 
    {
    playerFloor=1;
    playerRoom=1;
    energy=100;
    timeLeft=50;
    score=0;
    trips=3;
    auditCount=0;
    
    // Clear the inventory 
    for(int i=0; i<ITEMS; i++)
    { 
        inventory[i] = false;
    }
    // Reset all Objectives
    for(int i=0; i<OBJECTIVES; i++) 
    {
        objectives[i]=false;
    }
    }

    // Function to calculate the Player's score
   int calculateScore(const bool flags[]) 
{
    const int points[OBJECTIVES] = {10,10,10,10,30,10,0,20,20,0,100,0,100,100,100,0};

    int total = 0;

    for(int i=0; i<OBJECTIVES; i++) 
    {
        if(flags[i]) 
        {
            total+=points[i];
        }
    }
      return total;
}

    // Function to record player actions in the audit array
    void recordAction(int action, int oldE, int oldT) 
    {
        // Check if player has failed
        if(energy == 0 || timeLeft == 0) 
        {
            objectives[O_FAIL] = true;
        }
        // Update the Player's Score
        score = calculateScore(objectives);
        // Store the Action if Audit capacity is Available
        if(auditCount < MAX_AUDIT) 
        {
            int* row = audit[auditCount]; 

            // Record Action Details
            row[0]=action;
            row[1]=playerFloor;
            row[2]=playerRoom;
            row[3]=energy-oldE;
            row[4]=timeLeft-oldT;
            row[5]=energy;
            row[6]=timeLeft;
            row[7]=score;

            auditCount++;
        }
    }
