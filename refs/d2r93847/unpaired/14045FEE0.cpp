// 0x000000014045FEE0  Source/D2Game/Missiles/MissMode.cpp
// Server missile hit function 31 (Iblis-Codex MISSMODE_SrvHit31_FireHead): the missile's damage heals its owner,
// up to the owner's maximum life. Adapted from Iblis-Codex; the x64 damage record (list and callback storage with
// destructors) follows the verified Warlock routines.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x1AE];
    unsigned char nCollideKill;                      // +0x1AE
};

struct DamageCallbackStorage;
struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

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

// Frees the heap-held callback and marks the storage empty. Inlined into the zero-initialised damage's destructor,
// called out of line for the copied one. The second test reads the first byte (the tag bit) on its own, which keeps
// the original's re-read of the tagged word.
// 0x000000014007F5F0
inline void DamageCallbackStorage::Reset()
{
    if (nTaggedObject & 1)
    {
        DamageAllocator* const pAllocator = FOG_GetAllocator();
        const auto pfFree = pAllocator->pVTable->pfFree;
        void* pAllocation;
        if (aInlineData[0] & 1)
        {
            pAllocation = reinterpret_cast<void*>(nTaggedObject & ~1ull);
        }
        else
        {
            pAllocation = this;
        }
        pfFree(pAllocator, pAllocation);
    }
    nTaggedObject = 1;
}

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
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

// non-original: the zeroing of the scalar ranges is written through raw arrays, because the copy constructor
// (0x1404494B0) keeps this from being an aggregate that `= {}` would zero.
struct D2DamageStrc
{
    union
    {
        struct
        {
            unsigned int dwHitFlags;                 // +0x00
            unsigned short wResultFlags;             // +0x04
            unsigned short wExtra;                   // +0x06
            int nSkillId;                            // +0x08
            int _unk0x0C[3];
            int nTickCount;                          // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
            int dwEnDmgPct;                          // +0x1C
            int dwFireDamage;                        // +0x20
            int _unk0x24;
            int dwBurnLen;                           // +0x28
            int dwLtngDamage;                        // +0x2C
            int _unk0x30[3];
            int dwPoisLen;                           // +0x3C
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int dwColdLen;                           // +0x118
            int dwFrzLen;                            // +0x11C
            int nField0120;                          // +0x120
            int nField0124;                          // +0x124
            int _unk0x128;
            int nCalculatedEffect;                   // +0x12C
            int _unk0x130[5];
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
    D2DamageStrc(const D2DamageStrc& tOther);   // 0x00000001404494B0
    __forceinline ~D2DamageStrc() {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_0000000140465D60(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x0000000140465D60
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10

// 0x000000014045FEE0
int MISSMODE_SrvHit31_FireHead(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 5044 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 1;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner || !pUnit)
    {
        return 1;
    }

    D2DamageStrc damage;
    const int nDamage = sub_0000000140465D60(pGame, pMissile, pUnit, &damage);
    const int nHeal = nDamage < 0 ? 0 : nDamage;
    const int nMaxHp = STATLIST_GetMaxLifeFromUnit(pOwner);
    const int nHp = nHeal + STATLIST_UnitGetStatValue(pOwner, 6, 0);
    const int nNewHp = nHp < nMaxHp ? nHp : nMaxHp;
    STATLIST_SetUnitStat(pOwner, 6, nNewHp, 0);
    if (pMissilesTxtRecord->nCollideKill)
    {
        return 3;
    }

    return 2;
}
