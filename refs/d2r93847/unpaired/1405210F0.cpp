// 0x00000001405210F0  Source/D2Game/Skills/SkillWar.cpp
// The local damage-copy and cleanup layout follows the verified 0x14051ED00 candidate.

struct D2UnitStrc;
struct NextHitTableStrc {};
struct D2DamageStrc;
struct DamageAllocator;
struct DamageCallbackStorage;

struct D2GameStrc
{
    unsigned char pad00000[0x170];
    int nGameFrame;
    unsigned char pad00174[0x1aa80 - 0x174];
    NextHitTableStrc tNextHit;
};

void sub_000000014007F5F0(DamageCallbackStorage* pStorage); // 0x000000014007F5F0
DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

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
            sub_000000014007F5F0(this);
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
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    char aDamage[0x40];
    DamageList damageList;
    char aOtherFields[0x100];
    DamageCallbackStorage callback;
};

struct WarlockNextHitPayload
{
    D2DamageStrc tDamage;
    int nHitParam;
    int nNextDelay;
};

struct WarlockNextHitContext
{
    D2GameStrc* pGame;
    D2UnitStrc* pAttacker;
    void* pReserved;
    const WarlockNextHitPayload* pPayload;
};

void sub_0000000140324820(NextHitTableStrc* pTable, int nCastId, int nTargetId, int nTargetType, int nGameFrame, int nDelay, int nAttackerType, int nAttackerId, int nHitParam); // 0x0000000140324820
int sub_0000000140324A50(NextHitTableStrc* pTable, int nCastId, int nTargetId, int nTargetType, int nGameFrame); // 0x0000000140324A50
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330
int GetUnitCastId(D2UnitStrc* pUnit); // 0x000000014034B6C0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
void sub_00000001404494B0(D2DamageStrc* pDestination, const D2DamageStrc* pSource); // 0x00000001404494B0
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pTarget, D2DamageStrc* pDamage); // 0x000000014044A9B0
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pTarget, int nArg4, D2DamageStrc* pDamage); // 0x000000014044CE80

// 0x00000001405210F0
int sub_00000001405210F0_ApplyNextHitDamage(const WarlockNextHitContext* pContext, D2UnitStrc* pTarget)
{
    const WarlockNextHitPayload* const pPayload = pContext->pPayload;
    if (pPayload->nNextDelay > 0)
    {
        const int nFrame = pContext->pGame->nGameFrame;
        const int nTargetType = UNITS_GetUnitType(pTarget);
#line 1466 "D2Game\\src\\Skills\\SkillWar.cpp"
        const int nTargetId = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
        const int nCastId = GetUnitCastId(pContext->pAttacker);
        if (!sub_0000000140324A50(&pContext->pGame->tNextHit, nCastId, nTargetId, nTargetType, nFrame))
            return 1;
    }

    D2DamageStrc tDamage;
    sub_00000001404494B0(&tDamage, &pPayload->tDamage);
    SUNITDMG_ExecuteEvents(pContext->pGame, pContext->pAttacker, pTarget, 1, &tDamage);
    SUNITDMG_ExecuteMissileDamage(pContext->pGame, pContext->pAttacker, pTarget, &tDamage);

    if (pPayload->nNextDelay > 0)
    {
        const int nHitParam = pPayload->nHitParam;
#line 1479 "D2Game\\src\\Skills\\SkillWar.cpp"
        const int nAttackerId = UNITS_GetUnitId(pContext->pAttacker, __FILE__, __LINE__);
        const int nAttackerType = UNITS_GetUnitType(pContext->pAttacker);
        const int nDelay = pPayload->nNextDelay;
        const int nFrame = pContext->pGame->nGameFrame;
        const int nTargetType = UNITS_GetUnitType(pTarget);
#line 1477 "D2Game\\src\\Skills\\SkillWar.cpp"
        const int nTargetId = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
        const int nCastId = GetUnitCastId(pContext->pAttacker);
        sub_0000000140324820(&pContext->pGame->tNextHit, nCastId, nTargetId, nTargetType, nFrame,
            nDelay, nAttackerType, nAttackerId, nHitParam);
    }
    return 1;
}