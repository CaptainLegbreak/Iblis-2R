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
    int nTickCount;                         // 0x18
    char unk0x1C[0x24];
    DamageList damageList;
    char aOtherFields[0x100];
    DamageCallbackStorage callback;
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};

struct D2AreaDamageStrc
{
    const Damage_1403991D0* pDamage;        // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    int nInnerRadiusSquared;                // 0x10
};

struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    void* pReserved;                        // 0x10
    const D2AreaDamageStrc* pArgs;          // 0x18
};

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline int UNITS_GetDistanceSquared(D2UnitStrc* pUnit, int nX, int nY)
{
    const int nUnitY = UNITS_GetYPosition(pUnit);
    const int nUnitX = UNITS_GetXPosition(pUnit);
    const int nDeltaX = nUnitX - nX;
    const int nDeltaY = nUnitY - nY;
    return nDeltaX * nDeltaX + nDeltaY * nDeltaY;
}

// Aura callback of a blast with an inner circle: only targets inside it take the lasting part of the damage.
// 0x000000014045D8B0
int sub_000000014045D8B0(const D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pTarget)
{
    const D2AreaDamageStrc* pArgs = pAuraCallback->pArgs;
    if (!pArgs)
        return 0;
    Damage_1403991D0 tDamage(*pArgs->pDamage);
    if (pArgs->nInnerRadiusSquared < UNITS_GetDistanceSquared(pTarget, pArgs->nX, pArgs->nY))
        tDamage.nTickCount = 0;
    else if (tDamage.nTickCount > 0)
        tDamage.wResultFlags |= 1;
    SUNITDMG_ExecuteEvents(pAuraCallback->pGame, pAuraCallback->pOwner, pTarget, 1, reinterpret_cast<D2DamageStrc*>(&tDamage));
    SUNITDMG_ExecuteMissileDamage(pAuraCallback->pGame, pAuraCallback->pOwner, pTarget, reinterpret_cast<D2DamageStrc*>(&tDamage));
    return 1;
}
