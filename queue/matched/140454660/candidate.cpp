// Ported from D2R 93847 0x000000014051EAD0 by tools/port93847.py (pair: compiled-similar, high). The 93847 comments below are kept.
// Damage context uses the same layout as the verified Warlock hit routines.
// DATATBLS_ApplyRatio is adapted from D2MOO, MonsterTbls.cpp (MIT).
struct D2UnitStrc;
struct D2GameStrc;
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

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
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

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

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
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int aFieldsBeforeList[14];
    DamageList damageList;
    int aFieldsBeforeAmount[7];
    int nAmount;
    int aOtherFields[8];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

struct Unit;
int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x0000000140256210
void SUNITDMG_ExecuteMissileDamage(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, D2DamageStrc*); // 0x000000014039A0C0
void SUNITDMG_ExecuteEvents(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, D2DamageStrc*); // 0x0000000140398940

__forceinline int ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if (nDivisor <= (nValue >> 4))
            return static_cast<int>(static_cast<unsigned>(nMultiplier) * static_cast<unsigned>(nValue / nDivisor));
        return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
    }
    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned>(nValue) * static_cast<unsigned>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned>(nMultiplier) * static_cast<unsigned>(nValue)) / nDivisor;
}

// 0x0000000140454660
int sub_0000000140454660(D2GameStrc* pGame, D2UnitStrc* pSource, D2UnitStrc* pTarget, int nPercent)
{
    if (nPercent > 0)
    {
        const int nValue = STATLIST_GetMaxLifeFromUnit((Unit*)pTarget);
        D2DamageStrc tDamage{};
        tDamage.wResultFlags = 0x21;
        tDamage.dwHitFlags = 0x1000;
        tDamage.nAmount = ApplyRatio(nValue, nPercent, 100);
        SUNITDMG_ExecuteEvents(pGame, pSource, pTarget, 0, &tDamage);
        SUNITDMG_ExecuteMissileDamage(pGame, pSource, pTarget, &tDamage);
        return 1;
    }
    return 0;
}

