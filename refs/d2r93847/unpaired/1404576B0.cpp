// 0x00000001404576B0  D2Game\src\Missiles\MissMode.cpp
// D2R-only missile pulse (MissMode.cpp): every max(+0x5C, 1) frames of the missile's life, damages everything within
// the missile formula +0x1C8 of the point the damage record names (0x1404327D0 with the damage-copy callback
// 0x140464610, filter 0xA783), with its owner's hit damage (0x140465420), the record's hit and result flags and its
// hit class, under the missile's cast id. The first pulse sets the missile's +0x1C bit 4; later ones drop result
// flag 0x40 (which otherwise takes the missile's coordinates as the point). Then the usual do handler (0x140463100).
// Shape after the verified MissMode pulse 0x140466EA0.
#include "D2Assert.h"

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2UnitStrc;

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2MissilesTxt
{
    char _unk0x00[0x5C];
    int n5C;                                         // +0x5C
    char _unk0x60[0xD0 - 0x60];
    unsigned int dwHitFlags;                         // +0xD0
    unsigned short wResultFlags;                     // +0xD4
    char _unk0xD6[0x1C8 - 0xD6];
    unsigned int dwCalc1C8;                          // +0x1C8
};

// An optional 24-byte value (three scalars, not a buffer: it sits below the damage record on the frame); only its
// "has a value" byte is written here.
struct D2OptionalAreaStrc
{
    D2OptionalAreaStrc() : bHasValue(false) {}

    void* pBegin;                                    // +0x00
    void* pEnd;                                      // +0x08
    void* pCapacity;                                 // +0x10
    bool bHasValue;                                  // +0x18
};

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
            if (nTaggedObject & 1)
            {
                DamageAllocator* const pAllocator = FOG_GetAllocator();
                const auto pfFree = pAllocator->pVTable->pfFree;
                auto* const pAllocation = GetObject();
                pfFree(pAllocator, pAllocation);
            }
            nTaggedObject = 1;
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
    int _unk0x08[4];
    int nTickCount;                                  // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
    int dwEnDmgPct;                                  // +0x1C
    int _unk0x20[3];
    int dwLtngDamage;                                // +0x2C
    int _unk0x30[4];
    DamageList damageList;
    int _unk0x118[9];
    D2CoordStrc tCoord;                              // +0x13C
    int nEffectParam;                                // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
    bool bEffectEnabled;                             // +0x148
    unsigned char nConvType;                         // +0x149
    char _unk0x14A[0x2];
    int dwConvPct;                                   // +0x14C
    int _unk0x150[2];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

struct D2MissileHitArgsStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pAttacker;                           // +0x08
    D2DamageStrc tDamage;                            // +0x10
};

struct D2AuraCallbackStrc;
struct D2WarlockDamageContext;
struct D2WarlockDamagePayload;
typedef int (*DamageFinderCallback)(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nMissileId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
int MISSILE_EvaluateMissileFormula(unsigned char nDataSet, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x00000001403B4A90
void sub_0000000140465420(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x0000000140465420
int MISSILE_GetDataField1C(D2UnitStrc* pMissile);   // 0x00000001403BB080
void sub_00000001403BD3D0(D2UnitStrc* pMissile, int nValue);   // 0x00000001403BD3D0
int MISSILE_GetHitClass(D2UnitStrc* pItem);   // 0x00000001403BB260
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000143E2B652_Unknown(D2UnitStrc* pUnit, int nCastId);
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned int nTargetFilter, DamageFinderCallback pCallback, const D2WarlockDamagePayload* pPayload, int nFlags, const char* szFile, int nLine);   // 0x00000001404327D0
int sub_0000000140464610(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);   // 0x0000000140464610
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x00000001404576B0
int sub_00000001404576B0(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 7516 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 2;
    }

    int nInterval = pMissilesTxtRecord->n5C;
    if (nInterval < 1)
    {
        nInterval = 1;
    }

    if (MISSILE_GetFramesElapsed(pMissile) % nInterval)
    {
        return sub_0000000140463100(pGame, pMissile);
    }

    const int nLevel = sub_00000001403BB470(pMissile);
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
#line 7532 "D2Game\\src\\Missiles\\MissMode.cpp"
    const int nRange = MISSILE_EvaluateMissileFormula(pGame->nDataSet, pMissile, pOwner, pMissilesTxtRecord->dwCalc1C8, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__), nLevel);
    if (nRange <= 0)
    {
        return sub_0000000140463100(pGame, pMissile);
    }

    D2MissileHitArgsStrc args = {};
    args.pGame = pGame;
    args.pAttacker = pOwner;
    sub_0000000140465420(pGame, pOwner, pMissile, nullptr, &args.tDamage);
    args.tDamage.dwHitFlags |= pMissilesTxtRecord->dwHitFlags;
    args.tDamage.wResultFlags |= pMissilesTxtRecord->wResultFlags;
    if (MISSILE_GetDataField1C(pMissile) & 4)
    {
        args.tDamage.wResultFlags &= ~0x40;
    }
    else
    {
        sub_00000001403BD3D0(pMissile, MISSILE_GetDataField1C(pMissile) | 4);
    }

    const int nHitClass = MISSILE_GetHitClass(pMissile);
    if ((nHitClass & 0xF0) && (nHitClass & 0x0F))
    {
        args.tDamage.nEffectParam = nHitClass;
        args.tDamage.bEffectEnabled = true;
    }

    if (args.tDamage.wResultFlags & 0x40)
    {
        UNITS_GetCoords(pMissile, &args.tDamage.tCoord);
    }

    const int nPreviousCastId = GetUnitCastId(pOwner);
    sub_0000000143E2B652_Unknown(pOwner, GetUnitCastId(pMissile));
    SKILLS_IterateAuraTargets(pGame, pMissile, args.tDamage.tCoord.nX, args.tDamage.tCoord.nY, nRange, 0xA783, reinterpret_cast<DamageFinderCallback>(sub_0000000140464610), reinterpret_cast<const D2WarlockDamagePayload*>(&args), 0, "D2Game\\src\\Missiles\\MissMode.cpp", 7574);
    sub_0000000143E2B652_Unknown(pOwner, nPreviousCastId);
    return sub_0000000140463100(pGame, pMissile);
}
