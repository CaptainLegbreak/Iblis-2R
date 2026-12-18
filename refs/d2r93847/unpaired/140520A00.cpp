// 0x0000000140520A00  Source/D2Game/Skills/SkillWar.cpp
// Damage and aura fields follow D2MOO (MIT); damage storage reuses the verified sibling layout.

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
    union
    {
        unsigned char aInlineData[0x28];
        unsigned __int64 nTaggedObject;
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


struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nTableSet;
};

struct D2SkillsTxt
{
    unsigned char pad0000[0x6e];
    short wAuraOverlay;
    unsigned int dwAuraFilter;
    unsigned char pad0074[0x10];
    int dwAuraRangeCalc;
    unsigned char pad0088[0xfe];
    unsigned short wResultFlags;
    unsigned int dwHitFlags;
    int nEffectParam;
};

struct WarlockAreaDamageArgs
{
    D2DamageStrc tDamage;
    int nOverlayId = -1;
    const D2SkillsTxt* pSkillsTxt;
    int nSkillId;
    int nSkillLevel;
};

struct D2AuraCallbackStrc;
using AuraCallback = int (*)(D2AuraCallbackStrc*, D2UnitStrc*);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nTableSet, int nSkillId); // 0x0000000140097790
int sub_0000000140214160(unsigned char nTableSet); // 0x0000000140214160
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int sub_00000001403B5160(unsigned char nTableSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel); // 0x00000001403B5160
void sub_00000001404328B0(D2GameStrc* pGame, D2UnitStrc* pCenter, D2UnitStrc* pOwner, int nRange, unsigned int dwFilter, AuraCallback pCallback, void* pArgs, int nFlags, const char* szFile, int nLine); // 0x00000001404328B0
bool sub_0000000140432C40(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel); // 0x0000000140432C40
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel); // 0x0000000140437D00
void sub_0000000140438090(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel); // 0x0000000140438090
D2UnitStrc* sub_0000000140490300(D2GameStrc* pGame, D2UnitStrc* pMissile); // 0x0000000140490300
int sub_000000014051E4B0(D2AuraCallbackStrc* pContext, D2UnitStrc* pUnit); // 0x000000014051E4B0

// 0x0000000140520A00
int sub_0000000140520A00_ApplyAreaDamage(D2GameStrc* pGame, D2UnitStrc* pSource, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pOwner = UNITS_GetUnitType(pSource) == 3 ? sub_0000000140490300(pGame, pSource) : pSource;
    if (!pOwner)
        return 0;

    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(pGame->nTableSet, nSkillId);
    if (!pSkillsTxt)
        return 0;

    WarlockAreaDamageArgs tArgs{{}, -1, pSkillsTxt, nSkillId, nSkillLevel};
    tArgs.nOverlayId = pSkillsTxt->wAuraOverlay;
    sub_0000000140438090(pOwner, &tArgs.tDamage, nSkillId, nSkillLevel);
    sub_0000000140437D00(pOwner, &tArgs.tDamage, nSkillId, nSkillLevel);
    tArgs.tDamage.bEffectEnabled = true;

    if (const int nEffectParam = pSkillsTxt->nEffectParam)
        tArgs.tDamage.nEffectParam = nEffectParam;
    else
    {
        const bool bHaveOverlay = tArgs.nOverlayId > 0 && tArgs.nOverlayId < sub_0000000140214160(pGame->nTableSet);
        tArgs.tDamage.nEffectParam |= bHaveOverlay ? 0 : 0xd;
    }

    tArgs.tDamage.dwHitFlags |= pSkillsTxt->dwHitFlags;
    tArgs.tDamage.wResultFlags = pSkillsTxt->wResultFlags | 0x4001;
    if (!sub_0000000140432C40(pGame, pOwner, pSkillsTxt, nSkillId, nSkillLevel))
    {
        const int nRange = sub_00000001403B5160(pGame->nTableSet, pOwner, pSkillsTxt->dwAuraRangeCalc, nSkillId, nSkillLevel);
#line 2349 "D2Game\\src\\Skills\\SkillWar.cpp"
        sub_00000001404328B0(pGame, pSource, pOwner, nRange, pSkillsTxt->dwAuraFilter, sub_000000014051E4B0, &tArgs, 0, __FILE__, __LINE__);
    }
    return 1;
}