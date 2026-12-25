#include "D2Assert.h"
extern "C" void*memcpy(void*,const void*,unsigned long long);
#pragma intrinsic(memcpy)
struct D2GameStrc;struct EventNode{unsigned char type;char a1[0x37];EventNode*next;};struct MonRecord{char a[0x8A];unsigned char aiDelay[3];};struct MonsterData{MonRecord*row;char a8[0x28];unsigned char flags;char a31[0x57];unsigned char config[16];};
struct D2UnitStrc{int type,cls,id,mode;MonsterData*data;char a18[0xC0];D2GameStrc*game;char aE0[0x44];unsigned flags,flagsEx;char a12C[0x1C];EventNode*events;};
struct D2GameStrc{char a[0x101];unsigned char gameType;char a102[2];unsigned char difficulty,pad105,version,pad107;int rules;char a10C[0x64];int frame;};struct List;struct Game_14032D230;struct Game_1402EB5B0;struct Unit_1402EB5B0;
void sub_00000001402554A0(D2UnitStrc*, int, int); // 0x00000001402554A0
struct Unit_140185C60;
int sub_0000000140255B30(Unit_140185C60*, int); // 0x0000000140255B30
void sub_000000014032D230(Game_14032D230*,D2UnitStrc*,int); // 0x000000014032D230
void sub_00000001402EB5B0(Game_1402EB5B0*,Unit_1402EB5B0*); // 0x00000001402EB5B0
void EVENT_SetEvent(D2GameStrc*,D2UnitStrc*,int,unsigned,int,int,int); // 0x00000001402EC310
inline int Dead(D2UnitStrc* u)
{
    if (!u)
        return true;
    if (u->flags & 0x10000)
        return true;
    switch (u->type)
    {
        case 0:
            return u->mode == 0 || u->mode == 17;
        case 1:
            return u->mode == 0 || u->mode == 12;
    }
    if (u->flagsEx & 0x4000000)
        return true;
    return false;
}

inline D2GameStrc*GetGame(D2UnitStrc*u){D2_ASSERT(u);return u->game;}
struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};

struct Block_140377340
{
    Style_140377340 tStyle;                 // 0x00
    int aRest[11];
};

struct OwnStyleData_140377340
{
    char unk0x00[0x70];
    unsigned char nFlags;                   // 0x70
    char unk0x71[7];
    Block_140377340 tBlock;                 // 0x78
};

struct GameStyle_140377340
{
    char unk0x000[0x101];
    unsigned char nThird;                   // 0x101
    char unk0x102[2];
    unsigned char nFirst;                   // 0x104
    char unk0x105;
    unsigned char nSecond;                  // 0x106
    char unk0x107;
    int nValue;                             // 0x108
};

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->type == 1)
    {
        OwnStyleData_140377340* pData = *reinterpret_cast<OwnStyleData_140377340**>(reinterpret_cast<char*>(pUnit) + 0x10);
        if (pData && (pData->nFlags & 4))
        {
            Block_140377340 tBlock = pData->tBlock;
            tStyle = tBlock.tStyle;
        }
    }
    return tStyle;
}

inline MonRecord* GetRow(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->type != 1)
        return nullptr;
    if (!pUnit->data)
        return nullptr;
    return pUnit->data->row;
}

// Full primary SUnitDmg845 RemoveFreeze, independently current3949C0 callback binding. Modern callback ABI explicitly supplied by ordinary213000.cpp17/31: dataset,D2UnitStrc,state,List; all4retained.
__forceinline void Rest(D2UnitStrc* u, int state)
{
sub_00000001402554A0(u, state, 0);
    sub_000000014032D230(reinterpret_cast<Game_14032D230*>(GetGame(u)), u, 1);
    if (!u || u->type != 1)
        return;
    D2GameStrc* g = GetGame(u);
    if (!g)
        return;
    MonRecord* row = u->data ? u->data->row : nullptr;
    if (!row)
        return;
    const Style_140377340 rules = GetStyle(g, u);
    int delay;
    if (!rules.nThird && !rules.nValue)
        delay = row->aiDelay[0];
    else
        delay = row->aiDelay[rules.nFirst];
    if (delay == 0)
        delay = 15;
    for (EventNode* e = u->events; e;)
    {
        EventNode* next = e->next;
        if (e->type == 2)
            sub_00000001402EB5B0(reinterpret_cast<Game_1402EB5B0*>(g), reinterpret_cast<Unit_1402EB5B0*>(e));
        e = next;
    }
    EVENT_SetEvent(g, u, 2, delay + g->frame, 0, 0, 0);
}

// 0x0000000140349210
void RemoveFreeze(unsigned char version, D2UnitStrc* u, int state, List* list)
{
    if (!Dead(u) || !sub_0000000140255B30(reinterpret_cast<Unit_140185C60*>(u), state))
        Rest(u, state);
}
