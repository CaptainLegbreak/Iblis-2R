#include "D2Assert.h"
struct Event{unsigned char type;char gap[0x37];Event*next;};struct Seed{unsigned low,high;};struct Unit{int type,cls,id,mode;char gap10[0x18];Seed seed;char gap30[0x118];Event*events;};struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;};struct Style{int value;unsigned char first,second,third;};struct MonRecord{char gap[0x90];short params[8][3];};
int sub_0000000140255080(Unit*); // 0x140255080

// Actual matched unit-style helper; private full body exposes genuine preserved registers.
struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};

struct Block_140377340
{
    char aHeader[0x14];      // 0x00
    Style_140377340 tStyle;  // 0x14
    char aRest[0x3C - 0x1C]; // 0x1C (0x3C bytes in all)
};

struct Data_140377340
{
    char pad0[0x30];
    unsigned char nFlags;    // 0x30
    char pad31[0x78 - 0x31];
    Block_140377340 tBlock;  // 0x78
};

struct Unit_140377340
{
    int nType;               // 0x00
    char pad4[0x10 - 4];
    Data_140377340* pData;   // 0x10
};

struct Defaults_140377340
{
    char pad0[0x101];
    unsigned char nThird;    // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nFirst;    // 0x104
    char pad105;
    unsigned char nSecond;   // 0x106
    char pad107;
    int nValue;              // 0x108
};

static __declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340*,Unit_140377340*);
// The style for a unit: a type-1 unit whose data has flag 4 set uses its own, everything else the defaults.
// 0x0000000140377340
static Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit)
{
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}


// iblis: differs actual8B context return and equivalent partial Unit/Game pointers.
MonRecord*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
// iblis: differs same actual MonStats record, consumed AIparams90..BF only.
void sub_0000000140335020(Game*,Event*); // 0x140335020
// iblis: differs actual event pointer identity/prefix, ordinary source event deletion API.
void EVENT_SetEvent(Game*,Unit*,int,unsigned,int,int,int); // 0x140336780
// iblis: differs equivalent actual Game/Unit identity, physical seven sourceformals.
inline void Delete(Game*g,Unit*u){if(u){for(Event*e=u->events;e;){Event*next=e->next;if(e->type==7)sub_0000000140335020(g,e);e=next;}}}
inline unsigned long long Roll(Seed*s){auto n=(unsigned long long)s->low*0x6AC690C5+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return n;}
// Full source MonsterUnique1725. Modern eventcustomId preserves actual lowbyte UMod; typed context replaces direct difficulty read.
// 0x1403DA340
void sub_00000001403DA340(Game*g,Unit*u,unsigned char mod,int unique){if(u&&u->mode!=0)return;if(sub_0000000140255080(u)!=0)return;auto c=sub_0000000140377340(reinterpret_cast<Defaults_140377340*>(g),reinterpret_cast<Unit_140377340*>(u));MonRecord*r=sub_000000014006CAE0(g->version,u?u->cls:-1);D2_ASSERT(u);Delete(g,u);if((int)((unsigned)Roll(&u->seed)%100)<r->params[7][c.nFirst])EVENT_SetEvent(g,u,7,g->frame+10*r->params[0][c.nFirst]+1,mod,0,0);}
