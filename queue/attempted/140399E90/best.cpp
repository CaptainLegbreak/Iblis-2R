// iblis: std:c++17
// The helpers defined inline have no call here: the link inlined them.

#include <algorithm>

struct D2GameStrc;
struct D2StatListExStrc;
struct D2UnitStrc
{
    unsigned int dwUnitType;                         // 0x000
    char unk0x04[0x84];
    D2StatListExStrc* pStatListEx;          // 0x088
    char unk0x90[0x12D];
    unsigned char tableIndex;               // 0x1BD
};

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
    D2DamageStrc(const D2DamageStrc& other);   // 0x00000001403991D0

    unsigned int dwHitFlags;                // 0x000
    unsigned short wResultFlags;            // 0x004
    unsigned short wExtra;                  // 0x006
    int unk0x008[14];                       // 0x008
    DamageList damageList;                  // 0x040
    int unk0x118[7];                        // 0x118
    int nTotalDamage;                       // 0x134
    int unk0x138[3];                        // 0x138
    int nHitClass;                          // 0x144
    bool bFixedHitClass;                    // 0x148
    char unk0x149[0xF];
    DamageCallbackStorage callback;         // 0x158
};

struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListExStrc* pStatListEx, int nLayerStatId, Record_1400F94C0* pItemStatCost);   // 0x0000000140250F10
int sub_0000000140283B00(D2UnitStrc* pUnit);   // 0x0000000140283B00
void sub_0000000140399D30(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x0000000140399D30
void sub_00000001403BAC50(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, unsigned char nPercent, int bHit, int bArg5, int nHitClass);   // 0x00000001403BAC50

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListExStrc* pStatListEx = pUnit->pStatListEx;
    if (!pStatListEx)
        return 0;
    Record_1400F94C0* pItemStatCost = sub_00000001400F94C0(pUnit->tableIndex, nStatId);
    if (!pItemStatCost)
        return 0;
    return sub_0000000140250F10(pStatListEx, (nStatId << 16) + nLayer, pItemStatCost);
}

inline const float& Clamp(const float& fValue, const float& fMin, const float& fMax)
{
    if (fMin > fValue)
        return fMin;
    return fValue > fMax ? fMax : fValue;
}

// Tells the clients about a hit: what it hit with and how much of the defender's life it took.
// 0x0000000140399E90
void SUNITDMG_SendHit(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, const D2DamageStrc* pDamage)
{
    if (!pDefender || pDefender->dwUnitType > 1)
        return;
    const int bHit = pDamage->wResultFlags & 1;
    const int bCritical = bHit && (pDamage->wResultFlags & 0x2000);
    int nHitClass = pDamage->nHitClass;
    unsigned char nPercent = 0;
    if (bHit)
    {
        if (pDamage->nTotalDamage > 0)
        {
            const int nMaxLife = STATLIST_UnitGetStatValue(pDefender, 7, 0) >> 8;
            const float fRatio = static_cast<float>(pDamage->nTotalDamage >> 8) / static_cast<float>(nMaxLife);
            nPercent = static_cast<unsigned char>(Clamp(fRatio, 0.0f, 1.0f) * 255.0f);
        }
    }
    else
    {
        D2DamageStrc tDamage(*pDamage);
        if (!tDamage.bFixedHitClass && !(tDamage.nHitClass & 0xF))
            tDamage.nHitClass |= sub_0000000140283B00(pAttacker);
        sub_0000000140399D30(nullptr, nullptr, nullptr, &tDamage);
        nHitClass = tDamage.nHitClass;
    }
    sub_00000001403BAC50(pAttacker, pDefender, nPercent, bHit, bCritical, nHitClass);
}
