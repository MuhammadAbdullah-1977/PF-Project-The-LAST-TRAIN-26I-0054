#include "logger.h"
#include "util.h"
#include <fstream>
#include <cstring>

using namespace std;

    bool saveGameStateToFile(const char* filename) 
    {
        ofstream out(filename);
        
        if(!out)
        {
          return false;
        }

        // Save player statistics
        out << "LAST_TRAIN_SAVE_1\n" << playerFloor << ' '<< playerRoom << ' '<< energy <<' '<< timeLeft <<' '<< score <<' '<< trips <<' '<< auditCount <<'\n';
        
        for(int i=0; i<ITEMS; i++) 
        {
            out << inventory[i] <<' '<< remaining[i] <<'\n';
        }
        for(int i=0; i<OBJECTIVES; i++) 
        {
            out<<objectives[i]<<' ';
        }
        out<<'\n';

        for(int i=0; i<auditCount; i++) 
        {
            for(int j=0; j<8; j++) 
            {
                out << audit[i][j]  << ' ';
            }
          out<<'\n';
        }

            out << "END\n";
            out.flush();
            
            return static_cast<bool>(out);
}

    bool loadGameStateFromFile(const char* filename) 
    {
        ifstream in(filename);
        if(!in) 
        {
            return false;
        }

        char magic[40]  = {};
        in.width(sizeof(magic));
        in>>magic;

        if(strcmp(magic,"LAST_TRAIN_SAVE_1")!=0) 
        {
            return false;
        }

        int f,r,e,t,s,tr,count;

        if(!(in>>f>>r>>e>>t>>s>>tr>>count) || !validRoom(f,r) ||  e<0 || e>100 || t<0 || t>100 || tr<0 || tr>3 || count<0 || count > MAX_AUDIT) 
        {
            return false;
        }

        bool inv[ITEMS]={};
        bool flags[OBJECTIVES]={};
        
        int rem[ITEMS]={};
        int log[MAX_AUDIT][8]={};

        for(int i=0; i<ITEMS; i++) 
        {
            int value;
            if(!(in >> value >> rem[i]) || (value!=0 && value!=1) || rem[i] < 0 || rem[i] > (i == PACK ? 2 : 1)) 
            {
                return false;
            }

            inv[i] = value == 1;
            if(inv[i] && rem[i]!=0)
            {
              return false;
            }
         }

            for(int i=0; i < OBJECTIVES; i++) 
            {
                int value;
                if(!(in >> value) || (value!=0 && value!=1)) 
                {
                    return false;
                }
                flags[i] = value == 1;
            }

             if(s!=calculateScore(flags) || flags[O_FAIL]!=(e == 0 || t == 0) || (flags[O_WIN] && flags[O_FAIL])) 
             {
                return false;
             }
            if(flags[O_MASTER]!=inv[MASTER] || flags[O_PASS]!=inv[PASS] || flags[O_CARRIER]!=inv[CARRIER] || flags[O_TRAINKEY]!=inv[TRAINKEY]) 
            {
                return false;
            }
            if(flags[O_FUSE_FOUND]!=(inv[FUSE] || flags[O_FUSE]) || flags[O_LIFT]!=flags[O_FUSE] || (inv[FUSE] && flags[O_FUSE])) 
            {
                return false;
            }
            if(flags[O_CABINET] && !(flags[O_CLUE4] && flags[O_CLUE2] && flags[O_CLUE7])) 
            {
                return false;
            }

            if(inv[TRAINKEY] && !flags[O_CABINET]) 
            {
                return false;
            }
            if(flags[O_PASSENGER] && !inv[MEDKIT]) 
            {
                return false;
            }
            if(flags[O_CAT] && !inv[CARRIER]) 
            {
                return false;
            }
            if(flags[O_WIN]!=flags[O_TRAIN]) 
            {
                return false;
            }
            if(flags[O_WIN] && !(inv[TRAINKEY] && flags[O_PASSENGER] && flags[O_CAT] && flags[O_FUSE] && flags[O_PASS] && f == 5 && r == 2)) 
            {
                return false;
            }
            if(rem[PASSENGER]!=(flags[O_PASSENGER] ? 0 : 1) || rem[CAT]!=(flags[O_CAT] ? 0 : 1)) 
            {
                return false;
            }
            const int fixed[4] = {CLUE4,CLUE2,CLUE7,PANEL};

            for(int i=0; i<4; i++) 
            {
                if(inv[fixed[i]] || rem[fixed[i]]!=1) 
                {
                    return false;
                }
            }
            if(inv[PACK] || inv[TOOLKIT] || inv[TOKEN] || inv[CAT] || inv[PASSENGER]) 
            {
                return false;
            }
            
            const int pickups[7]={MASTER,PASS,MEDKIT,CARD,TRAINKEY,CARRIER,FUSE};
        
            for(int i=0; i<7; i++) 
            {
                int item=pickups[i];
                bool taken=inv[item] || (item == FUSE && flags[O_FUSE]);
        
                if(rem[item]!=(taken?0:1)) 
                {
                    return false;
                }
            }
    
            if(!inv[CARD] && tr!=3) 
            {
                return false;
            }

            for(int i=0; i<count; i++) 
            {
                for(int j=0; j<8; j++) 
                {
                    if(!(in >> log[i][j]))
                    {
                         return false;
                    }
                }

                 if(log[i][0] <1 || log[i][0] > 6 || !validRoom(log[i][1],log[i][2]) || log[i][5] < 0 || log[i][5] > 100 || log[i][6] < 0 || log[i][6] > 100 || log[i][7] < 0 ||  log[i][7] > 520) 
                 {
                    return false;
                 }

                int prevE = i == 0 ? 100 : log[i-1][5];
                int prevT = i == 0 ? 50 : log[i-1][6];
        
                if(log[i][3]!=log[i][5]-prevE || log[i][4]!=log[i][6]-prevT) 
                {
                    return false;
                }
         }

        if(count > 0 && (log[count-1][1]!=f || log[count-1][2]!=r || log[count-1][5]!=e || log[count-1][6]!=t || log[count-1][7]!=s)) 
        {
            return false;
        }
        if(count == 0 && (e!=100 || t!=50 || s!=0 || tr!=3)) 
        {
            return false;
        }
    
        char end[10]={};
        in.width(sizeof(end));
        in>>end;
    
        if(!in || strcmp(end,"END")!=0) 
        {
            return false;
        }

        char extra;
        
        if(in >> extra) 
        {
            return false;
        }
        // Only now commit: a malformed file cannot partly overwrite the live state.
    playerFloor=f;
    playerRoom=r;
    energy=e;
    timeLeft=t;
    score=s;
    trips=tr;
    auditCount=count;

        for(int i=0; i<ITEMS; i++) 
        {
            inventory[i]=inv[i];
            remaining[i]=rem[i];
        }
        for(int i=0; i<OBJECTIVES; i++) 
        {
            objectives[i]=flags[i];
        }

        for(int i=0; i<count; i++)
        {
           for(int j=0; j<8; j++) 
           {
            audit[i][j]=log[i][j];
           }
        }
            return true;
        }

        bool writeGameSummaryReport(const char* filename) 
        {
            ofstream out(filename);
            
            if(!out) 
            {
                return false;
            }
            out << "THE LAST TRAIN - FINAL SESSION REPORT\nResult: " << (objectives[O_WIN]?"VICTORY":"DEFEAT") << '\n';
    
            out << "Score: "<< score << "\nEnergy: "<< energy <<"\nTime: "<< timeLeft <<"\nRoom: F"<< playerFloor <<"-R"<< playerRoom <<"\nEmergency trips: "<< trips <<"\nMaximum score: 520\nObjectives:\n";
    
            for(int i=0; i<OBJECTIVES; i++) 
            {
                out<<(objectives[i]?"YES ":"NO  ")<<objectiveNames[i]<<'\n';
            }

             out << "Audit: accepted gameplay actions only; no timestamps.\nCodes: 1 move, 2 inspect, 3 collect, 4 use, 5 unlock, 6 board\n";
            
             out <<"step action floor room deltaE deltaT energy time score\n";
   
             for(int i=0; i<auditCount; i++) 
             {
                out << i+1; 
                
                for(int j=0; j<8; j++) 
                {
                    out <<' '<< audit[i][j];
                }
                    out<<'\n';
            }

            out.flush();
            
            return static_cast< bool >(out);
}


// File persistence for savegame.txt and game_summary.txt using primitive variables
