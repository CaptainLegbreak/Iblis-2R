// The helpers defined inline have no call here: the link inlined them.

struct D2DamageStrc;
struct D2UnitStrc;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];    // 0x00
        unsigned long long nTaggedObject;   // 0x00
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* getObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (DamageCallbackObject* pObject = getObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();                 // 0x00
    void (*pfFree)(DamageAllocator*, void*); // 0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;   // 0x00
};

struct DamageListEntry { int aWords[3]; };

struct DamageList
{
    DamageListEntry* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0xC0];                     // 0x18

    __forceinline DamageList() : pData(reinterpret_cast<DamageListEntry*>(aInline)), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;                // 0x00
    unsigned short wResultFlags;            // 0x04
    unsigned short wExtra;                  // 0x06
    int aDamage[4];                         // 0x08
    int nTickCount;                       // 0x18
    int unk0x1C[9];                         // 0x1C
    DamageList damageList;                  // 0x40
    int unk0x118[11];                       // 0x118
    int nEffectParam;                       // 0x144
    int unk0x148[4];                        // 0x148
    DamageCallbackStorage callback;         // 0x158
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x120];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x8D];
    unsigned char tableIndex;                 // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x16C];
    int nSkillUseCounter;                        // 0x16C
};

struct Record_1402B5C00
{
    char unk0x00[0xC];
    int enabled;                                // 0x0C
};
int sub_0000000140254590(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x0000000140254590
Record_1402B5C00* sub_00000001402B5C00(unsigned char tableIndex, int bExpansion, int nClassId);   // 0x00000001402B5C00
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014039A0C0

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return nMultiplier * (nValue / nDivisor);
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return nValue * (nMultiplier / nDivisor);
    }
    return nMultiplier * nValue / nDivisor;
}

inline int MONSTERS_IsHireling(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    Record_1402B5C00* pRecord = sub_00000001402B5C00(pUnit->tableIndex, pUnit->tableIndex != 1, pUnit->dwClassId);
    return pRecord && pRecord->enabled;
}

inline int GAME_GetNextCastId(D2GameStrc* pGame)
{
    unsigned int nCastId = -1;
    if (pGame)
    {
        nCastId = pGame->nSkillUseCounter == 0x7FFFFFFE ? 1 : pGame->nSkillUseCounter + 1;
        pGame->nSkillUseCounter = nCastId;
    }
    return nCastId;
}

inline unsigned int UNITS_GetOwnerGUID(D2UnitStrc* pUnit)
{
    unsigned int nCastId = -1;
    if (pUnit)
        nCastId = pUnit->dwOwnerGUID;
    return nCastId;
}

inline void UNITS_SetOwnerGUID(D2UnitStrc* pUnit, int nCastId)
{
    if (pUnit)
        pUnit->dwOwnerGUID = nCastId;
}

// Deals a share of a hit's physical damage again, by a percentage stat of the attacker, under a cast id of its own. Players
// and hirelings take an eighth.
// 0x00000001403B6990
void sub_00000001403B6990(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pAttacker, const D2DamageStrc* pDamage, int nStat)
{
    int nPercent = sub_0000000140254590(pAttacker, nStat, 0);
    if (nPercent <= 0)
        return;
    if (pTarget && (pTarget->dwUnitType == 0 || MONSTERS_IsHireling(pTarget)))
    {
        nPercent = (nPercent + 4) / 8;
        if (nPercent <= 0)
            return;
    }
    D2DamageStrc tDamage = {};
    tDamage.nTickCount = DATATBLS_ApplyRatio(pDamage->nTickCount, nPercent, 100);
    tDamage.nEffectParam = 0x8D;
    tDamage.wResultFlags = 0x4021;
    const int nCastId = UNITS_GetOwnerGUID(pAttacker);
    UNITS_SetOwnerGUID(pAttacker, GAME_GetNextCastId(pGame));
    SUNITDMG_ExecuteEvents(pGame, pAttacker, pTarget, 1, &tDamage);
    SUNITDMG_ExecuteMissileDamage(pGame, pAttacker, pTarget, &tDamage);
    UNITS_SetOwnerGUID(pAttacker, nCastId);
}
