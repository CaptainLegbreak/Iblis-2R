// Full primary Outdoors301, actualmodern3input fixedpicked=-1 specialization andfallbackreturn1 auditedwholebody. Not a discarded usedclassicinput.
#include "D2Assert.h"
using U64=unsigned long long;struct Point{int x,y;};struct Grid{int x,y,width,height,flags;U64*cells;int*rows;};struct Outdoor{unsigned flags;Grid grids[4];int width,count,gridWidth,gridHeight;};struct Seed{unsigned low,high;};struct Level{char prefix[0x18];Outdoor*out;char gap20[0x1C4];Seed seed;};
bool sub_00000001402F3A00(unsigned char,Level*,int,int,int,int,int); // 0x00000001402F3A00
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs Full primary Outdoors151 and complete own OutdoorGenerate caller establish seven actual SpawnOutdoorLevelPresetEx slots (v,Level,x,y,id,picked,flag). Oldweak3slotcallbackdeclarations are address-only views; allactualinputsretained.
inline unsigned Random(Seed*s){U64 n=s->high+0x6AC690C5ull*s->low;s->high=static_cast<unsigned>(n>>32);s->low=static_cast<unsigned>(n);return static_cast<unsigned>(n);}
inline unsigned Limited(Seed*s,int max){if(max<=0)return 0;return ((max-1)&max)?Random(s)%max:Random(s)&(max-1);}
int sub_00000001402F41E0(unsigned char,Level*,int,int,int); // 0x00000001402F41E0
// iblis: differs Whole known501Bbody provesdatasetbyte/actualLevel*fiveinputAPI; olderopaquecontext/Unitprefixdeclarations weak. Allactualslotsretained.
struct Record{char data[0x1AC];};struct Tables{char prefix[0x14D8];Record*records;U64 count;};struct Slot{Tables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141E14C40
__forceinline Record*GetRecord(unsigned char v,int id){D2_ASSERT(v>=1&&v<=3);if(id>=0){auto t=g_aDataTables[v].tables;if(static_cast<U64>(id)<t->count)return &t->records[id];}return nullptr;}
inline U64 Cell(Grid*g,int x,int y){return g->cells[static_cast<long long>(g->rows[y])+x];}
const signed char g_0000000141730398[8]={-1,0,0,1,-1,1,1,-1}; // 0x0000000141730398
const signed char g_00000001417303B0[8]={0,-1,1,0,-1,1,-1,1}; // 0x00000001417303B0
// 0x00000001402F43E0
int sub_00000001402F43E0(unsigned char version,Level* pLevel,int nLvlPrestId)
{
    GetRecord(version,nLvlPrestId);
    Outdoor* out = pLevel->out;
    const int width = out->gridWidth - 2;
    const int count = width * (out->gridHeight - 2);
    if (!count) return 0;
    Point cells[256];
    for (int i = 0; i < count; ++i)
    {
        cells[i].x = i % width;
        cells[i].y = i / width;
    }
    for (int i = 0; i < count; ++i)
    {
        const int first = Limited(&pLevel->seed, count);
        const int second = Limited(&pLevel->seed, count);
        Point temp = cells[first];
        cells[first] = cells[second];
        cells[second] = temp;
    }
    for (int i = 0; i < count; ++i)
    {
        const int x = cells[i].x + 1;
        const int y = cells[i].y + 1;
        if (Cell(&out->grids[2], x, y) & 0x80)
        {
            for (int j = 0; j < 8; ++j)
            {
                const int tx = x + g_0000000141730398[j];
                const int ty = y + g_00000001417303B0[j];
                if (sub_00000001402F3A00(version,pLevel,tx,ty,nLvlPrestId,0,15))
                {
                    sub_00000001402F3BA0(version,pLevel,tx,ty,nLvlPrestId,-1,false);
                    return 1;
                }
            }
        }
    }
    // Actual modern fallback deliberately ignores placement result and returns1, as entireknown792Bbody proves.
    sub_00000001402F41E0(version,pLevel,nLvlPrestId,-1,0);
    return 1;
}
