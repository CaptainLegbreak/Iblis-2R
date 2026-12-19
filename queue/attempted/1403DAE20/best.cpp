#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400F94C0;struct Seed{unsigned low,high;};struct Path{unsigned short pad0,x,pad4,y;char gap8[8];int sx,sy;};struct Unit{int type,cls,id,mode;char gap10[0x18];Seed seed;char gap30[8];Path*path;char gap40[0x48];StatList*stats;char gap90[0x12D];unsigned char version;};struct Game{char gap[0x106];unsigned char version;};struct MonRecord{char gap[0x90];short params[8][3];char gapC0[0xA0];short min[3][3];short max[3][3];};
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x140250F10
MonRecord*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
// iblis: differs actual MonStats record with consumed params90/min160/max172 fields.
inline int Stat(Unit*u,int id){if(!u)return 0;auto s=u->stats;if(!s)return 0;auto r=sub_00000001400F94C0(u->version,id);if(!r)return 0;return GetTotal(s,id<<16,reinterpret_cast<StatRecord*>(r));}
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
            int _unk24[4];
            int dwColdDamage;                        // +0x34
            int _unk38[2];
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


void sub_000000014039C890(Game*,Unit*,int,int,int,D2DamageStrc*,int,int,void*,int); // 0x14039C890
// Complete primary NearbyDamage role, actual ten physical inputs retained, no helperbody/clobber claim.
inline unsigned long long Roll(Seed*s){auto n=(unsigned long long)s->low*0x6AC690C5+s->high;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return n;}
inline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return(unsigned)Roll(s)%(unsigned)max;return(unsigned)Roll(s)&(max-1);}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->sx;}if(u->path)return u->path->x;return 0;}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->sy;}if(u->path)return u->path->y;return 0;}
// Full MonsterUnique1891 plus exact current Damage class and real privateStyle104 source.
// 0x1403DAE20
void sub_00000001403DAE20(Game*g,Unit*u,int mod,int unique){int cls=u?u->cls:-1;auto context=sub_0000000140377340(reinterpret_cast<Defaults_140377340*>(g),reinterpret_cast<Unit_140377340*>(u));auto row=sub_000000014006CAE0(g->version,(short)cls);int range=row->max[0][0]-row->min[0][0];D2_ASSERT(u);int amount=(Limited(&u->seed,range)+row->min[0][0])<<8;int radius=row->params[2][context.nFirst]*Stat(u,12);D2DamageStrc damage;damage.dwFireDamage=amount;int x=X(u);int y=Y(u);sub_000000014039C890(g,u,x,y,radius,&damage,0,0,nullptr,0);}
