// Full primary Outdoors244; current5inputs preserveoffset, fixedflags15 positively proved in whole501Bbody.
#include "D2Assert.h"
using U64=unsigned long long;struct Point{int x,y;};struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};struct Outdoor{unsigned flags;Grid grids[4];int width,count,gridWidth,gridHeight;};struct Seed{unsigned low,high;};struct Level{char prefix[0x18];Outdoor*out;char gap20[0x1C4];Seed seed;};
bool sub_00000001402F3A00(unsigned char,Level*,int,int,int,int,int); // 0x00000001402F3A00
// iblis: differs its own code reads seven arguments (r8 and r9 are int, three more on the stack); the unit that names three only takes its address
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs Full primary Outdoors151 and complete own OutdoorGenerate caller establish seven actual SpawnOutdoorLevelPresetEx slots (v,Level,x,y,id,picked,flag). Oldweak3slotcallbackdeclarations are address-only views; allactualinputsretained.
inline unsigned Random(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=static_cast<unsigned>(n>>32);s->low=static_cast<unsigned>(n);return static_cast<unsigned>(n);}
inline unsigned Limited(Seed*s,int max){if(max<=0)return 0;return ((max-1)&max)?Random(s)%max:Random(s)&(max-1);}
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x00000001402F41E0
int sub_00000001402F41E0(unsigned char version,Level* pLevel,int nLevelPrestId,int nRand,int nOffset)
{
    ParamHold<int> t_nRand(nRand);
    Point pCoord[256];

    const int nWidth = pLevel->out->gridWidth - 2;
    const int nArea = nWidth * (pLevel->out->gridHeight - 2);

    if (nArea)
    {
        for (int i = 0; i < nArea; ++i)
        {
            pCoord[i].x = i % nWidth;
            pCoord[i].y = i / nWidth;
        }

        for (int i = 0; i < nArea; ++i)
        {
            const int nRand1 = Limited(&pLevel->seed, nArea);
            const int nRand2 = Limited(&pLevel->seed, nArea);

            const Point tCoord = pCoord[nRand1];
            pCoord[nRand1] = pCoord[nRand2];
            pCoord[nRand2] = tCoord;
        }

        for (int i = 0; i < nArea; ++i)
        {
            const int x = pCoord[i].x + 1;
            const int y = pCoord[i].y + 1;

            if (sub_00000001402F3A00(version,pLevel,x,y,nLevelPrestId,nOffset,15))
            {
                sub_00000001402F3BA0(version,pLevel,x,y,nLevelPrestId,t_nRand.v,false);
                return 1;
            }
        }
    }

    return 0;
}
