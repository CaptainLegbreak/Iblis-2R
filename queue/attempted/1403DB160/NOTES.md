
## 2r-lanes0709-esk (esk), 2026-12-19 13:48:31

Full primary MonsterUnique2240 SuicideExplode with exact180B Damage class from3C7AC0/currentcoldfields34/118 independently proved3C7300. Actual56B MonStatsInit,8CalculateStats slots,11CreateAtOffset slots,10NearbyDamage slots allretained. CurrentStyle104B completeprivatecopy freshlyEQUAL, no partialclobber claims. CurrentclassIDfirstrecordlookup explicit MOVSX EDX,AX afternullable32bitread is modelled as signedlow16conversion, canonicalgetterint retained; CalcStats separatelyreloads FULL32 classID AFTER opaque Level call, no stale cachedID. This is observed caller conversion, not a claim Unit.classId is16bit. Difficulty keeps actualStyle byte type.
FIDELITY WARNINGS: first1198 source replaced required seed-accessor D2_ASSERT(u) with return; REJECTED and saved explicitly rejected-missing-assert1198.cpp. Never submit/reuse that raw-distancebest. Second1229 restoresactualassert but stillcachedclassID acrossopaqueLevel, REJECTED asstale alias model. Third1241correctreload/byte difficulty. Fourth1229 uses completeprivateStyle104EQUAL. Fifth1232correctobservedfirstlookupconversion, fullStyle104stillEQUAL. Mainnative1199 remains broad getter/zero-result/RA/seed/publication scheduling; no tinyhit or mainparityclaim.
No grammar/flags/checker/image/settings/padding/omittedformals or fakehelper preservation. Fivecompiles,preferredcorrectmain1232 source below so any invalidautobest cannotmislead.

`cpp
#include "D2Assert.h"
// Full MonsterUnique.cpp2192 BugLightning, current cooldown/cast-ID/initialization-selector representation.
struct Monster{char unknown[0x1a];unsigned short typeFlags;int lastFrame;};
struct Path{unsigned short unused,x,unused4,y;};struct StaticPath{char unknown[0x10];int x,y;};
struct StatList;struct StatRecord;
struct Unit{int type,classId,id,mode;Monster*monster;char gap18[0x10];unsigned seedLow,seedHigh;char gap30[8];union{Path*path;StaticPath*staticPath;};char gap40[0x48];StatList*stats;char gap90[0x12d];unsigned char version;};
struct Game{char gap[0x106];unsigned char version;char gap107[0x65];int castId,frame;};
struct Record_1400F94C0{char bytes[0x144];};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
// Actual source coordinate getters were LTCG-inlined in retail, including inside the four-direction loop.
__forceinline int GetX(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int GetY(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
inline int Level(Unit*u){if(u){auto stats=u->stats;if(stats){auto record=sub_00000001400F94C0(u->version,12);if(record)return GetTotal(stats,0xc0000,reinterpret_cast<StatRecord*>(record));}}return 0;}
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

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140BB4BD0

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
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
inline void DamageCallbackStorage::Reset(){sub_000000014005F1C0((Tagged14005F1C0*)this);}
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
            int unknown24[4];int dwColdDamage; // +0x34, proved exact3C7300
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int dwColdLen;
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
namespace StylePrivate{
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

// The style for a unit: a type-1 unit whose data has flag 4 set uses its own, everything else the defaults.

static __declspec(noinline) Style_140377340 Lookup(Defaults_140377340*,Unit_140377340*);
}
// Complete verified Style body; private visibility exposes real clobbers, no fabricated preservation.
// 0x0000000140377340

StylePrivate::Style_140377340 StylePrivate::Lookup(StylePrivate::Defaults_140377340* pDefaults, StylePrivate::Unit_140377340* pUnit)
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

Unit* sub_00000001403AF750(Game*,int,Unit*,int,int,unsigned,int,int,int,int,int); // 0x00000001403AF750
// iblis: differs actual11-slot missile helper; sixth is current castID, all observed user inputs preserved.
struct MonStatsInit{int minHP,maxHP,AC,TH,Exp,A1Min,A1Max,A2Min,A2Max,S1Min,S1Max,ElMin,ElMax,ElDur;};
static_assert(sizeof(MonStatsInit)==0x38,"primary D2MonStatsInit.h complete layout");
void sub_00000001402B13B0(unsigned char,int,int,int,int,int,MonStatsInit*,int); // 0x00000001402B13B0
// The observed eighth current input is zero; its semantic name is unrecovered, not claimed unused.
struct Difficulty{char unknown[0x60];int corpsePercent,fireEnchantPercent;char tail[0x1c];};
static_assert(sizeof(Difficulty)==132,"actual exact Difficulty loader row");
struct Tables{char unknown[0x1518];Difficulty*rows;unsigned long long count;};struct Slot{Tables*tables;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141E14C40
__forceinline Difficulty* GetDifficulty(unsigned char version,int difficulty){D2_ASSERT(static_cast<unsigned char>(version-1)<=2);auto table=g_aDataTables[version].tables;int index=difficulty?difficulty:0;int last=(int)table->count-1;if(index>last)index=last;return table->rows+index;}
void sub_000000014039C890(Game*,Unit*,int,int,int,D2DamageStrc*,int,int,int,int); // 0x000000014039C890
// Actual primary nearby-missile damage helper, all ten source/current slots retained, including finaldebug0/line581.
// Literal primary MonsterUnique.cpp1832 limited-roll/seed boundaries, high-word store first.
__forceinline unsigned RollSeed(Unit*u){unsigned long long seed=(unsigned long long)u->seedLow*0x6ac690c5+u->seedHigh;u->seedHigh=(unsigned)(seed>>32);u->seedLow=(unsigned)seed;return (unsigned)seed;}
__forceinline unsigned Limited(Unit*u,int max){if(max<=0)return 0;if((max-1)&max)return RollSeed(u)%(unsigned)max;return RollSeed(u)&(max-1);}

struct Record_14006CAE0{char unknown[0x90];short ai[8][3];char tail[0x13c];};
static_assert(sizeof(Record_14006CAE0)==0x1fc,"canonical matched MonStats record extent");
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
// Full primary MonsterUnique2240 CastSuicideExplodeMissile, exact shared180BDamage class.
// 0x00000001403DB160
void sub_00000001403DB160(Game*g,Unit*u,int mod,int unique){
 int classId=u?u->classId:-1;
 // Current call-site conversion is explicit MOVSX EDX,AX after the nullable32-bit class read.
 // Model precisely that signed-low16 input conversion; the canonical record getter still takes int,
 // and the later stats calculation reloads the full32-bit classId independently.
 auto record=sub_000000014006CAE0(g->version,static_cast<short>(classId));
 auto style=StylePrivate::Lookup(reinterpret_cast<StylePrivate::Defaults_140377340*>(g),reinterpret_cast<StylePrivate::Unit_140377340*>(u));auto difficulty=style.nFirst;int coldLength=record->ai[0][difficulty];
 int gameType=style.nThird||style.nValue?1:0;
 MonStatsInit stats={};int level=Level(u);int calcClassId=u?u->classId:-1;
 sub_00000001402B13B0(g->version,calcClassId,gameType,difficulty,level,8,&stats,0);
 D2_ASSERT(u);
 const int amount=(Limited(u,stats.A1Max-stats.A1Min)+stats.A1Min)<<8;
 D2DamageStrc damage;damage.wResultFlags|=8;damage.nTickCount=amount;
 g->castId=g->castId==0x7ffffffe?1:g->castId+1;unsigned castId=g->castId;
 Unit*missile;
 if(coldLength==1){damage.dwFireDamage=amount;missile=sub_00000001403AF750(g,427,u,0,1,castId,0,0,GetX(u),GetY(u),1);}
 else if(coldLength>=2){damage.dwColdDamage=amount;damage.dwColdLen=coldLength;missile=sub_00000001403AF750(g,428,u,0,1,castId,0,0,GetX(u),GetY(u),1);}
 else missile=sub_00000001403AF750(g,426,u,0,1,castId,0,0,GetX(u),GetY(u),1);
 const int x=GetX(u),y=GetY(u);
 if(missile)sub_000000014039C890(g,missile,x,y,record->ai[3][difficulty],&damage,0,0,0,0x581);
}

`
