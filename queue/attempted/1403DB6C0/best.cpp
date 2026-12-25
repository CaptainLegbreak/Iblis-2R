#include "D2Assert.h"
// Full MonsterUnique.cpp2192 BugLightning, current cooldown/cast-ID/initialization-selector representation.
struct Monster{char unknown[0x1a];unsigned short typeFlags;int lastFrame;};
struct Path{unsigned short unused,x,unused4,y;};struct StaticPath{char unknown[0x10];int x,y;};
struct StatList;struct StatRecord;
struct Unit{int type,classId,id,mode;Monster*monster;char gap18[0x10];unsigned seedLow,seedHigh;char gap30[8];union{Path*path;StaticPath*staticPath;};char gap40[0x48];StatList*stats;char gap90[0x12d];unsigned char version;};
struct Game{char gap[0x106];unsigned char version;char gap107[0x65];int castId,frame;};
struct Record_1400DD5D0{char bytes[0x144];};
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
// Actual source coordinate getters were LTCG-inlined in retail, including inside the four-direction loop.
__forceinline int GetX(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int GetY(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
inline int Level(Unit*u){if(u){auto stats=u->stats;if(stats){auto record=sub_00000001400DD5D0(u->version,12);if(record)return GetTotal(stats,0xc0000,reinterpret_cast<StatRecord*>(record));}}return 0;}
struct DamageCallbackStorage;
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};

struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140B3AC60

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    void Reset();

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            Reset();
        }
    }
};

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
inline void DamageCallbackStorage::Reset(){sub_000000014005EF70((Tagged14005F1C0*)this);}
struct DamageListEntry { int words[3]; };

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
            pData = nullptr;
        }
    }
};

// Non-original physical scalar-range zero views retained from the complete supported Damage class.
// Layout independently corroborated by current exact3991D0 copy source; no helper rework.
struct D2DamageStrc
{
    union
    {
        struct
        {
            unsigned int dwHitFlags;                 // +0x00
            unsigned short wResultFlags;             // +0x04
            unsigned short wExtra;                   // +0x06
            int _unk0x08[4];
            int nTickCount;                          // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
            int dwEnDmgPct;                          // +0x1C
            int dwFireDamage;                        // +0x20
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int _unk0x118;
            int dwFrzLen;
            int _unk0x120[9];
            int nEffectParam;                        // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
            bool bEffectEnabled;                     // +0x148
            unsigned char nConvType;                 // +0x149
            int dwConvPct;                           // +0x14C
            int _unk0x150[2];
        };
        int aTail[0x10] = {};
    };
    DamageCallbackStorage callback;                  // +0x158

    D2DamageStrc() = default;
    __forceinline ~D2DamageStrc() {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");


__forceinline int ApplyRatio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}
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

Unit* sub_0000000140363A40(Game*,int,Unit*,int,int,unsigned,int,int,int,int,int); // 0x0000000140363A40
// iblis: differs actual11-slot missile helper; sixth is current castID, all observed user inputs preserved.
struct MonStatsInit{int minHP,maxHP,AC,TH,Exp,A1Min,A1Max,A2Min,A2Max,S1Min,S1Max,ElMin,ElMax,ElDur;};
static_assert(sizeof(MonStatsInit)==0x38,"primary D2MonStatsInit.h complete layout");
void sub_0000000140269640(unsigned char,int,int,int,int,int,MonStatsInit*,int); // 0x0000000140269640
// The observed eighth current input is zero; its semantic name is unrecovered, not claimed unused.
struct Difficulty{char unknown[0x60];int corpsePercent,fireEnchantPercent;char tail[0x1c];};
static_assert(sizeof(Difficulty)==132,"actual exact Difficulty loader row");
struct Tables{char unknown[0x14F8];Difficulty*rows;unsigned long long count;};struct Slot{Tables*tables;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141D259C0
__forceinline Difficulty* GetDifficulty(unsigned char version,int difficulty){D2_ASSERT(static_cast<unsigned char>(version-1)<=2);auto table=g_aDataTables[version].tables;int index=difficulty?difficulty:0;int last=(int)table->count-1;if(index>last)index=last;return table->rows+index;}
void sub_0000000140351370(Game*,Unit*,int,int,int,D2DamageStrc*,int,int,int,int); // 0x0000000140351370
// Actual primary nearby-missile damage helper, all ten source/current slots retained, including finaldebug0/line581.
__forceinline unsigned Limited(Unit*u,int max){if(max<=0)return 0;unsigned long long seed=(unsigned long long)u->seedLow*0x6ac690c5+u->seedHigh;u->seedHigh=(unsigned)(seed>>32);u->seedLow=(unsigned)seed;if((max-1)&max)return (unsigned)seed%(unsigned)max;return (unsigned)seed&(max-1);}
// Full primary MonsterUnique1789 CastCorpseExplode. Current difficulty fields60/64 independently named by exact246960.
// 0x00000001403DB6C0
void sub_00000001403DB6C0(Game*g,Unit*u,int mod,int unique){
 const int x=GetX(u),y=GetY(u);
 g->castId=g->castId==0x7ffffffe?1:g->castId+1;
 auto missile=sub_0000000140363A40(g,117,u,0,1,g->castId,0,0,x,y,1);if(!missile)return;
 auto style=GetStyle(g,u);int gameType=style.nThird||style.nValue?1:0;
 MonStatsInit stats={};int level=Level(u);int difficulty=style.nFirst;
 sub_0000000140269640(g->version,u->classId,gameType,difficulty,level,1,&stats,0);
 auto record=GetDifficulty(g->version,difficulty);if(!record)return;
 int damageValue=ApplyRatio(stats.maxHP,record->corpsePercent,100);
 damageValue=ApplyRatio(damageValue,record->fireEnchantPercent,100);
 int minimum=ApplyRatio(damageValue,60,100);int roll=Limited(u,damageValue-minimum)+minimum;
 D2DamageStrc damage;damage.nTickCount=(int)((unsigned)roll<<6);damage.dwFireDamage=damage.nTickCount;
 sub_0000000140351370(g,missile,x,y,difficulty+4,&damage,0,0,0,0x581);
}
