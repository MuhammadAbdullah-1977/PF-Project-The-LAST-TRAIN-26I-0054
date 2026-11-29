#include "level.h"
#include "physics.h"
#include "util.h"
#include <fstream>
#include <cstring>
#include <cstdio>
#include <new>
#include <string>

using namespace std;

void releaseMap() 
{
    delete[] mapText;
    mapText = nullptr;
    mapLines = 0;
}
bool loadBuildingMap(const char* filename) 
{
    ifstream file(filename);

    if(!file) 
        return false;

    releaseMap();

    mapText = new(nothrow) char[MAP_ROWS*MAP_COLS]();

    if(mapText == nullptr) 
     return false;

    for(int i=0; i<ITEMS; i++) 
    {
        remaining[i] = 0;
        entityFloor[i] = 0;
        entityRoom[i] = 0;
    }

        for(int i=0; i<FLOORS-1; i++) 
            stairs[i] = false;

        lift1Available = false;
        lift2Available = false;

      // Reading Map lines
    while(mapLines < MAP_ROWS && file.getline(mapText + mapLines * MAP_COLS, MAP_COLS))
          { 
            mapLines++;
          }

    if(file.bad()) 
    {
        releaseMap();
        return false;
    }

    //Reject Additional Lines
    if(mapLines == MAP_ROWS && file.peek() != EOF)
    {
        releaseMap();
        return false;
    } 

    bool seen[FLOORS] = {};
    int l1Rows=0;

    for(int line=0; line < mapLines; line++) 
    {
        const char* row = mapText + line * MAP_COLS;

        if(strstr(row,"S1 = Staircase connecting F1-R1 and F2-R1")) 
            stairs[0]=true;

        if(strstr(row,"S2 = Staircase connecting F2-R1 and F3-R1")) 
            stairs[1]=true;

        if(strstr(row,"S3 = Staircase connecting F4-R1 and F5-R1")) 
            stairs[3]=true;

        if(strcmp(row,"LIFT 2 = Lift 2 (Floors 2, 4 and 5)")==0) 
            lift2Available=true;

        const char* first = strchr(row,'F');

        if(first == nullptr || first-row<2 || *(first-2)!='|' || strlen(first) < 5) 
            continue;

        int f=first[1]-'0';

        if(f < 1 || f > FLOORS || seen[f-1] || line+1 >= mapLines)
        {
            releaseMap(); 
            return false;
        }

        seen[f-1] = true;

        int positions[ROOMS]={};

        for(int r=1; r<=ROOMS; r++) 
        {
            char label[16];

            snprintf(label,sizeof(label),"F%d-R%d", f, r);

            const char* found = strstr(row,label);

            if(found == nullptr)
            { 
                releaseMap();
                return false;
            }

            positions[r-1] = static_cast<int>(found-row);

            if(r > 1 && positions[r-1]-positions[r-2]!= 12)
            {
                releaseMap(); 
                return false;
            }
        }

            for(int r=0; r<ROOMS-1; r++) 
            {
                int pos = positions[r+1]-2;

                if(pos < 1 || pos >= MAP_COLS)
                {
                    releaseMap();
                    return false;
                }

                char type=row[pos];

                if(type =='1' && row[pos-1]=='L') 
                    l1Rows++;

                if(type!='D' && type!= 'W' && type!= 'L' && type!= '#' && type!='1') 
                {
                    releaseMap();
                    return false;
                }

                horizontal[f-1][r]=type;
            }

            const char* entities = mapText + (line+1)* MAP_COLS;

            if(strlen(entities)<static_cast<unsigned>(positions[3]+9))
            {
                releaseMap(); 
                return false;
            }

            for(int r=0; r<ROOMS; r++) 
            {
                for(int col=positions[r]; col<positions[r]+9; col++) 
                 {
                    char ch = entities[col];

                        if(ch==' ') 
                            continue;

                        int item = -1;

                        for(int i=0; i<ITEMS; i++)
                        { 
                         if(symbols[i] == ch) 
                         {
                            item=i;
                            break;
                         }
                        }
                        if(item < 0 || remaining[item]!=0)
                        {
                            releaseMap();                   
                            return false;
                        }

                            entityFloor[item]=f;
                            entityRoom[item]=r+1;
                            remaining[item]=(item == PACK ? 2:1);
                    }
            }
    }

        lift1Available = (l1Rows == 2);
        const int ef[ITEMS]={1,1,2,3,3,3,3,3,4,4,4,4,5,5,5,5};
        const int er[ITEMS]={2,4,3,2,2,3,4,4,1,2,2,3,1,1,3,4};

        for(int f=0; f<FLOORS; f++)
        { 
          if(!seen[f])
          {
            releaseMap();
            return false;
          }
        }

        for(int i=0; i<ITEMS; i++)
        { 
          if(entityFloor[i]!=ef[i] || entityRoom[i]!=er[i])
          {
            releaseMap(); 
            return false;
          }
        }

                if(!(stairs[0] && stairs[1] && stairs[3] && lift1Available && lift2Available))
                {
                    releaseMap();
                    return false;
                }
                return true;
}

    bool loadInitialState(const char* filename) 
    {
        // Fixed initial scenario: every expected setting must occur once.
        ifstream file(filename);

        if(!file) 
            return false;
        const char* expected[] = 
        {
            "GAME_STATUS: NOT_STARTED",
            "START_ROOM: PLAYER_SELECTS",
            "INITIAL_ENERGY: 100",
            "INITIAL_TIME: 50",
            "INITIAL_SCORE: 0",
            "MAX_ENERGY: 100",
            "MAX_TIME: 100",
            "INITIAL_INVENTORY: NONE",
            "PASSENGER_RESCUED: NO",
            "CAT_RESCUED: NO",
            "CLUES_COLLECTED: NONE",
            "CABINET_UNLOCKED: NO",
            "TRAIN_KEY_COLLECTED: NO",
            "FUSE_INSTALLED: NO",
            "LIFT_PASS_COLLECTED: NO",
            "TRAIN_PREPARED: NO",
            "PLAYER_AT_TRAIN: NO"
        };

        bool seen[17]={};
        string line;

        while(getline(file,line)) 
            {
                if(!line.empty() && line.back() == '\r') line.pop_back();

                if(line.empty()) 
                    continue;

                int index = -1;

                for(int i=0; i<17; i++)
                { 
                    if(line == expected[i]) 
                    {
                        index = i;
                        break;
                    }
                }

                if(index < 0 || seen[index]) 
                    return false;

                seen[index]=true;
            }
            
            if(!file.eof()) 
                return false;

             for(int i=0; i<17; i++)
             { 
               if(!seen[i]) 
                 return false;
             }
                resetState();
                 return true;
            }

    bool validateStartingRoom(int f, int r) 
    {
        if(!validRoom(f,r)) 
            return false;

        bool visited[FLOORS][ROOMS] = {};

            int qf[20],qr[20];
            int head = 0,tail = 0;

            qf[tail]=f;
            qr[tail++]=r;

            visited[f-1][r-1] = true;
            while(head < tail) 
            {
            int cf = qf[head]; 
            int cr = qr[head++];

            for(int nf=1; nf <=FLOORS; nf++)
            { 
             for(int nr=1; nr<=ROOMS; nr++) 
             {
                if(!visited[nf-1][nr-1] && isDirectlyConnected(cf,cr,nf,nr)!=' ') 
                {
                visited[nf-1][nr-1]=true;
                qf[tail]=nf;
                qr[tail++]=nr;
                }
             }
            }
           }
                return tail == 20;  // Potential connectivity, ignoring collectible locks.
    }

// Modular implementation using primitive arrays for map parsing and verification
