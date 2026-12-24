struct Game{char gap[0x106];unsigned char version;};struct StatList;struct StatRecord;struct Record_1400DD5D0;struct Unit{int type,classId,id,mode;char gap10[0x78];StatList*stats;char gap90[0x58];int ownerType;unsigned ownerId;char gapF0[0x38];unsigned flagsEx;char gap12C[0x91];unsigned char version;};
struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};

struct Block_140377340
{
    int aHeader[8];                         // 0x00
    Style_140377340 tStyle;                 // 0x20
    int aRest[4];
};

struct OwnStyleData_140377340
{
    char unk0x00[0x58];
    union
    {
        Block_140377340 tBlock;             // 0x58
        struct { char unk0x58[0x18]; unsigned char nFlags; };   // 0x70
    };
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
struct MonRecord{char gap[0xA2];short hire[3];};
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x14020BB70
void STATLIST_SetUnitStat(Unit*,int,int,unsigned short); // 0x14020E5D0
// iblis: differs real primary layer is unsigned short, observed zero low16; canonical majority int is weak.
Unit*sub_000000014032BC80(Game*,int,unsigned); // 0x14032BC80
// iblis: differs same physical unsigned GUID representation, equivalent partial Unit/Game identities.

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(Game* pGame, Unit* pUnit)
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

MonRecord*sub_00000001400670E0(unsigned char,int); // 0x1400670E0
// iblis: differs same actual record identities, partial consumed views and equivalent Unit/Game prefixes.
inline int Stat(Unit*u,int id){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=sub_00000001400DD5D0(u->version,id);if(!record)return 0;return GetTotal(list,id<<16,reinterpret_cast<StatRecord*>(record));}
inline const int& Max(const int&a,const int&b){return a<=b?b:a;}
// Complete primary MonsterUnique.cpp1319; current source-known owner/context and MonStats hireling classification replace classic fixed RogueHire class test. No helper body claims.
// 0x1403DCA80
void sub_00000001403DCA80(Game*g,Unit*u,int mod,int unique){if(!u||u->type!=3)return;int min=Stat(u,21);int max=Stat(u,22);if(max<=0)return;if(!(u->flagsEx&0x400))return;Unit*owner=sub_000000014032BC80(g,u->ownerType,u->ownerId);if(!owner)return;Style_140377340 context=GetStyle(g,u);MonRecord*row=sub_00000001400670E0(g->version,(short)owner->classId);if(!row||!row->hire[context.nFirst])return;min+=Stat(owner,185)<<8;max+=Stat(owner,186)<<8;STATLIST_SetUnitStat(u,21,Max(0,min),0);STATLIST_SetUnitStat(u,22,Max(0,max),0);}

