// The helpers defined inline have no call here: the link inlined them.

struct D2GameStrc;
struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2DamageStrc;
struct DamageCallbackStorage;
struct DamageAllocator;

union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged); // 0x000000014005F1C0
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage); // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage); // 0x000000014039A0C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    unsigned __int64 nTaggedObject;
    char aInlineData[0x20];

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

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct DamageList
{
    void* pData;
    unsigned __int64 nSize;
    __int64 nCapacity;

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

struct Damage_1403991D0
{
    Damage_1403991D0(const Damage_1403991D0& other);   // 0x00000001403991D0

    int dwHitFlags;                         // 0x00
    unsigned short wResultFlags;            // 0x04
    char unk0x06[0x12];
    int nPhysicalDamage;                    // 0x18
    int unk0x1C;
    int nFireDamage;                        // 0x20
    int nBurnDamage;                        // 0x24
    int unk0x28;
    int nLightningDamage;                   // 0x2C
    int nMagicDamage;                       // 0x30
    int nColdDamage;                        // 0x34
    int nPoisonDamage;                      // 0x38
    int unk0x3C;
    DamageList damageList;
    char unk0x58[0xC0];
    int nLifeLeech;                         // 0x118
    int nManaLeech;                         // 0x11C
    int nStaminaLeech;                      // 0x120
    int nStunLength;                        // 0x124
    int unk0x128;                           // 0x128
    int unk0x12C;                           // 0x12C
    int unk0x130;                           // 0x130
    int unk0x134;                           // 0x134
    int unk0x138;                           // 0x138
    int unk0x13C;                           // 0x13C
    int unk0x140;                           // 0x140
    int unk0x144;                           // 0x144
    unsigned char unk0x148;                 // 0x148
    bool unk0x149;                          // 0x149
    int unk0x14C;                           // 0x14C
    char unk0x150[0x8];
    DamageCallbackStorage callback;
};

struct D2UnitStrc
{
    char unk0x00[0x124];
    unsigned int dwFlagEx;                  // 0x124
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int frame;                              // 0x170
};

struct StatList;
struct D2WarlockDamagePayloadStrc
{
    D2UnitStrc* pSource;                    // 0x00
    const Damage_1403991D0* pDamage;        // 0x08
    int nState;                             // 0x10
    int nCastId;                            // 0x14
    float fDamageMultiplier;                // 0x18
};
struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10];
    const D2WarlockDamagePayloadStrc* pArgs;   // 0x18
};
int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
// iblis: differs the same object under the type this unit uses
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bFlag);   // 0x0000000140379B10
StatList* sub_0000000140254A60(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
// iblis: differs the same object under the type this unit uses
unsigned short sub_0000000140456D30(unsigned char nVersion, StatList* pStatList, int nFrame, int nCastId);   // 0x0000000140456D30
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254220

inline bool UNITS_IsTargetable(D2UnitStrc* pUnit)
{
    return pUnit && (pUnit->dwFlagEx & 4) != 0;
}

inline void SUNITDMG_ScaleDamage(Damage_1403991D0* pDamage, float fMultiplier)
{
    pDamage->nPhysicalDamage = static_cast<int>(static_cast<float>(pDamage->nPhysicalDamage) * fMultiplier);
    pDamage->nFireDamage = static_cast<int>(static_cast<float>(pDamage->nFireDamage) * fMultiplier);
    pDamage->nBurnDamage = static_cast<int>(static_cast<float>(pDamage->nBurnDamage) * fMultiplier);
    pDamage->nLightningDamage = static_cast<int>(static_cast<float>(pDamage->nLightningDamage) * fMultiplier);
    pDamage->nMagicDamage = static_cast<int>(static_cast<float>(pDamage->nMagicDamage) * fMultiplier);
    pDamage->nColdDamage = static_cast<int>(static_cast<float>(pDamage->nColdDamage) * fMultiplier);
    pDamage->nPoisonDamage = static_cast<int>(static_cast<float>(pDamage->nPoisonDamage) * fMultiplier);
}

inline void SUNITDMG_ClearEffects(Damage_1403991D0* pDamage)
{
    pDamage->wResultFlags &= ~0x48;
    pDamage->nLifeLeech = 0;
    pDamage->nManaLeech = 0;
    pDamage->unk0x128 = 0;
    pDamage->unk0x12C = 0;
    pDamage->unk0x13C = 0;
    pDamage->unk0x140 = 0;
}

// Aura callback: a target with the state takes the payload's damage once per cast and frame, scaled and without its side effects.
// 0x0000000140456E60
int sub_0000000140456E60(const D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pTarget)
{
    const D2WarlockDamagePayloadStrc* pArgs = pAuraCallback->pArgs;
    if (!sub_000000014029D380(pTarget, pArgs->nState) || !UNITS_IsTargetable(pTarget) || !sub_0000000140379B10(pAuraCallback->pGame, pArgs->pSource, pTarget, true))
        return 0;
    StatList* pStatList = sub_0000000140254A60(pTarget, pArgs->nState);
    if (!pStatList)
        return 0;
    const unsigned short nLayer = sub_0000000140456D30(pAuraCallback->pGame->nItemsTxtVersion, pStatList, pAuraCallback->pGame->frame, pArgs->nCastId);
    if (!nLayer)
        return 0;
    STATLIST_SetStatValue(pAuraCallback->pGame->nItemsTxtVersion, pStatList, 0x54, pAuraCallback->pGame->frame, 0);
    STATLIST_SetStatValue(pAuraCallback->pGame->nItemsTxtVersion, pStatList, 0x163, nLayer, 0);
    STATLIST_SetStatValue(pAuraCallback->pGame->nItemsTxtVersion, pStatList, 0x54, pArgs->nCastId, nLayer);
    Damage_1403991D0 tDamage(*pArgs->pDamage);
    tDamage.wResultFlags |= 0x20;
    tDamage.unk0x130 = 0;
    tDamage.unk0x134 = 0;
    SUNITDMG_ClearEffects(&tDamage);
    tDamage.unk0x149 = false;
    tDamage.unk0x14C = 0;
    tDamage.nStaminaLeech = 0;
    tDamage.nStunLength = 0;
    tDamage.unk0x128 = 0;
    SUNITDMG_ScaleDamage(&tDamage, pArgs->fDamageMultiplier);
    SUNITDMG_ExecuteEvents(pAuraCallback->pGame, pArgs->pSource, pTarget, 1, reinterpret_cast<D2DamageStrc*>(&tDamage));
    SUNITDMG_ExecuteMissileDamage(pAuraCallback->pGame, pArgs->pSource, pTarget, reinterpret_cast<D2DamageStrc*>(&tDamage));
    return 1;
}
