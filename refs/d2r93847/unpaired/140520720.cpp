// 0x0000000140520720  Source/D2Game/Skills/SkillWar.cpp
// Damage flag nomenclature cross-checked against D2MOO (MIT). Storage layouts are x64.

struct D2GameStrc;
struct D2UnitStrc;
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
    unsigned __int64 nTaggedObject;
    unsigned __int64 aInlineData[4];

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
            if (nTaggedObject & 1)
            {
                DamageAllocator* const pAllocator = FOG_GetAllocator();
                const auto pfFree = pAllocator->pVTable->pfFree;
                pfFree(pAllocator, getObject());
            }
            nTaggedObject = 1;
        }
    }
};

struct DamageListEntry
{
    unsigned int nData[3];
};

struct DamageList
{
    void* pData;
    unsigned __int64 nSize;
    __int64 nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(static_cast<__int64>((1ull << 63) | 16))
    {
    }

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
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int nField0008;
    int nField000c;
    int nField0010;
    int nField0014;
    int nField0018;
    int nField001c;
    int nField0020;
    int nField0024;
    int nField0028;
    int nField002c;
    int nField0030;
    int nField0034;
    int nField0038;
    int nField003c;
    DamageList damageList;
    int nField0118;
    int nField011c;
    int nField0120;
    int nField0124;
    int nField0128;
    int nField012c;
    int nField0130;
    int nAmount;
    int nField0138;
    int nField013c;
    int nField0140;
    int nEffectParam;
    bool bEffectEnabled;
    unsigned char nField0149;
    unsigned short nField014a;
    unsigned int nField014c;
    unsigned __int64 nField0150;
    DamageCallbackStorage callback;
};

struct BloodOathHitContext
{
    int nAmount;
    int nRemaining;
    int nEffectParam;
    D2UnitStrc* pSource;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

void sub_0000000140427150(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nAmount, int nArg5, int nArg6, int nArg7, const char* szSource, D2DamageStrc* pDamage, int nArg10); // 0x0000000140427150
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pSource, D2UnitStrc* pTarget, D2DamageStrc* pDamage); // 0x000000014044A9B0
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pSource, D2UnitStrc* pTarget, int nArg4, D2DamageStrc* pDamage); // 0x000000014044CE80

// 0x0000000140520720
void sub_0000000140520720_ApplyBloodOathHit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, BloodOathHitContext* pContext)
{
    if (!pTarget || !pContext || pContext->nRemaining <= 0)
        return;

    --pContext->nRemaining;
    D2DamageStrc tDamage{};
    tDamage.dwHitFlags = 0x1000;
    tDamage.nEffectParam = pContext->nEffectParam;
    tDamage.wResultFlags = 0x4021;
    tDamage.nAmount = pContext->nAmount;
    tDamage.callback.nTaggedObject = 1;
    tDamage.bEffectEnabled = true;

    SUNITDMG_ExecuteEvents(pGame, pContext->pSource, pTarget, 0, &tDamage);
    sub_0000000140427150(pGame, pUnit, pTarget, tDamage.nAmount, 0, 0, tDamage.nAmount, "BLOODOATH", &tDamage, 1);
    SUNITDMG_ExecuteMissileDamage(pGame, pContext->pSource, pTarget, &tDamage);
}