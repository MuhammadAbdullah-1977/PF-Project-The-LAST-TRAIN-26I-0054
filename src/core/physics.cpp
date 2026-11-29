#include "physics.h"
#include "util.h"
#include <cstdlib>

using namespace std;

      // Function to check whether two rooms are directly connected
     char isDirectlyConnected(int f, int r, int nf, int nr) 
     {

        if(!validRoom(f, r) || !validRoom(nf, nr)) 
        {
            return ' ';
        }
        if(f == nf && abs(r-nr) == 1) 
        {
            int left=(r<nr?r:nr)-1;

            char type = horizontal[f-1][left];

            if(type!='#' && type!= ' ') 
            {
                return type;
            }
        }

        // Check Stair connection
        if(r == 1 && nr == 1 && abs(f-nf) == 1) 
        {
            int lower=(f<nf?f:nf)-1;
            if(stairs[lower]) 
            {
                return 'S';
            }
        }

        if(lift1Available && f <= 2 && nf <= 2 && f!= nf && (r == 2 || r == 3) && (nr == 2 || nr == 3)) 
        {
            return '1';
        }
        if(lift2Available && r == 4 && nr == 4 && f!=nf && (f == 2 || f == 4 || f == 5) && (nf == 2|| nf == 4 || nf == 5)) 
        {
            return '2';
        }
            return ' ';
}

      // Function to check whether the player can traverse a connection
    bool canTraverse(char type) 
    {
        if(type == 'L') 
        {
            return inventory[MASTER];
        }
        if(type == '2') 
        {
            if(objectives[O_FUSE]) 
            {
                return inventory[PASS];
            }   
              return inventory[CARD] && trips > 0;
        }
         // Check other available connections
            return type=='D'||type=='W'||type=='S'||type=='1';
}
       // Function to update player energy and time
        void applyResourceDelta(int de,int dt) 
        {
            energy = clampInt(energy + de, 0, 100);
            timeLeft = clampInt(timeLeft + dt, 0, 100);
        }


// Movement validation and resource adjustments without structures
