struct D2GameStrc;
struct D2UnitStrc;
struct D2DamageStrc;
struct DamageCallbackStorage;
struct DamageAllocator;

void sub_000000014007F5F0(DamageCallbackStorage* pStorage); // 0x000000014007F5F0
void sub_0000000140436E90(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, int nFlags); // 0x0000000140436E90
void sub_00000001404494B0(D2DamageStrc* pDestination, const D2DamageStrc* pSource); // 0x00000001404494B0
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

struct WarlockDamageContext
{
    D2GameStrc* pGame;
    D2UnitStrc* pAttacker;
    void* pReserved;
    const D2DamageStrc* pDamage;
};

// 0x000000014051ED00
int sub_000000014051ED00_ApplyCopiedDamage(const WarlockDamageContext* pContext, D2UnitStrc* pTarget)
{
    if (!pTarget)
        return 0;

    D2DamageStrc damage;
    sub_00000001404494B0(&damage, pContext->pDamage);
    sub_0000000140436E90(pContext->pGame, pContext->pAttacker, pTarget, &damage, 0);
    return 1;
}
