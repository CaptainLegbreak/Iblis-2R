// Adapted from Iblis-Codex SUNITDMG_AddExperienceForPlayer (1.14d, Source/D2Game/Unit/SUnitDmg.cpp) and D2MOO (MIT).
// D2R's unit-event trigger takes a type-erased callback (empty here), destroyed after the call.
using Size = unsigned long long;

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(struct DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();             // 0x00000001412063C0

struct D2UnitEventCallableStrc
{
    virtual void Destroy(bool bFree) = 0;
};

struct D2UnitEventCallback
{
    Size nTagged;                                    // the inline callable's vtable, or a heap callable | 1
    int aStorage[8];

    __forceinline D2UnitEventCallback() : nTagged(1)
    {
        for (int i = 0; i < 8; ++i) aStorage[i] = 0;
    }

    __forceinline D2UnitEventCallableStrc* Get()
    {
        return (nTagged & 1) ? reinterpret_cast<D2UnitEventCallableStrc*>(nTagged & ~1ull) : reinterpret_cast<D2UnitEventCallableStrc*>(this);
    }

    __forceinline ~D2UnitEventCallback()
    {
        if (D2UnitEventCallableStrc* pCallable = Get())
        {
            pCallable->Destroy(false);
            if (nTagged & 1)
            {
                DamageAllocator* pAllocator = FOG_GetAllocator();
                void (*pfFree)(DamageAllocator*, void*) = pAllocator->pVTable->pfFree;
                pfFree(pAllocator, Get());
            }
        }
    }
};

int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10
unsigned int sub_0000000140300920(unsigned char nDataSet, int nClassId, int nLevel);   // 0x0000000140300920
int sub_0000000140300BC0(unsigned char nDataSet, int nClassId, unsigned int nExperience);   // 0x0000000140300BC0
int sub_0000000140300C70(unsigned char nDataSet, int nClassId);   // 0x0000000140300C70
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_000000014052DA30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014052DA30
void sub_00000001405881E0(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, int nArg4, void* pArg5, D2UnitEventCallback* pCallback);   // 0x00000001405881E0

// 0x000000014044F2E0
void SUNITDMG_AddExperienceForPlayer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOldLevel, unsigned int nExperienceGained)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 0)
    {
        return;
    }

    const unsigned int nExperience = STATLIST_GetUnitBaseStat(pUnit, 13, 0);
    unsigned int nNewExperience = nExperienceGained + nExperience;
    const int nClassId = UNITS_GetUnitClassId(pUnit, "D2Game\\src\\Unit\\SUnitDmg.cpp", 4187);
    const unsigned int nMaxExperience = sub_0000000140300920(pGame->nDataSet, nClassId, sub_0000000140300C70(pGame->nDataSet, nClassId) - 1);
    if (nNewExperience > nMaxExperience)
    {
        nNewExperience = nMaxExperience;
    }

    STATLIST_SetUnitStat(pUnit, 29, nNewExperience - nExperience, 0);
    STATLIST_SetUnitStat(pUnit, 13, nNewExperience, 0);

    if (nOldLevel != sub_0000000140300BC0(pGame->nDataSet, nClassId, nNewExperience))
    {
        sub_000000014052DA30(pGame, pUnit);
        D2UnitEventCallback tCallback;
        sub_00000001405881E0(pGame, 12, pUnit, 0, nullptr, &tCallback);
    }
}



