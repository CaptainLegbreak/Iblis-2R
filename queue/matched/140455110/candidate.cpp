// The helpers defined inline have no call here: the link inlined them.

struct D2GameStrc;
struct D2UnitStrc;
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

    char aDamage[0x40];
    DamageList damageList;
    char aOtherFields[0x100];
    DamageCallbackStorage callback;
};

struct Holder_0000000140083570;
struct RangeList_1402CB400;
struct D2GameStrc
{
    char unk0x00[0x170];
    int frame;                              // 0x170
    char unk0x174[0x1929C];
    char tNextHit[1];                       // 0x19410
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x120];
    int dwOwnerGUID;                        // 0x12C
};

int sub_00000001402CB570(Holder_0000000140083570* pHolder, int nAct, int nId, int nType, unsigned int nTick);   // 0x00000001402CB570
int sub_00000001402CB400(RangeList_1402CB400* pList, unsigned int nKey, int nA, int nB, int nStart, int nCount);   // 0x00000001402CB400

struct WarlockNextHitPayload
{
    Damage_1403991D0 tDamage;               // 0x000
    int unk0x180;
    int nNextDelay;                         // 0x184
};

struct WarlockNextHitContext
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pAttacker;                  // 0x08
    void* pReserved;                        // 0x10
    const WarlockNextHitPayload* pPayload;  // 0x18
};

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    unsigned int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline int UNITS_GetOwnerGUID(D2UnitStrc* pUnit)
{
    unsigned int nId = -1;
    if (pUnit)
        nId = pUnit->dwOwnerGUID;
    return nId;
}

// Damages the target unless the payload's next-hit delay still protects it, then starts the delay again.
// 0x0000000140455110
int sub_0000000140455110_ApplyNextHitDamage(const WarlockNextHitContext* pContext, D2UnitStrc* pTarget)
{
    const WarlockNextHitPayload* const pPayload = pContext->pPayload;
    if (pPayload->nNextDelay > 0)
    {
        const int nFrame = pContext->pGame->frame;
        const int nTargetType = UNITS_GetUnitType(pTarget);
        const int nTargetId = UNITS_GetUnitId(pTarget);
        const int nCastId = UNITS_GetOwnerGUID(pContext->pAttacker);
        if (!sub_00000001402CB570(reinterpret_cast<Holder_0000000140083570*>(&pContext->pGame->tNextHit), nCastId, nTargetId, nTargetType, nFrame))
            return 1;
    }

    Damage_1403991D0 tDamage(pPayload->tDamage);
    SUNITDMG_ExecuteEvents(pContext->pGame, pContext->pAttacker, pTarget, 1, reinterpret_cast<D2DamageStrc*>(&tDamage));
    SUNITDMG_ExecuteMissileDamage(pContext->pGame, pContext->pAttacker, pTarget, reinterpret_cast<D2DamageStrc*>(&tDamage));

    if (pPayload->nNextDelay > 0)
    {
        const int nDelay = pPayload->nNextDelay;
        const int nFrame = pContext->pGame->frame;
        const int nTargetType = UNITS_GetUnitType(pTarget);
        const int nTargetId = UNITS_GetUnitId(pTarget);
        const int nCastId = UNITS_GetOwnerGUID(pContext->pAttacker);
        sub_00000001402CB400(reinterpret_cast<RangeList_1402CB400*>(&pContext->pGame->tNextHit), nCastId, nTargetId, nTargetType, nFrame, nDelay);
    }
    return 1;
}
