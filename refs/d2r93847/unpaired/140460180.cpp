// 0x0000000140460180  D2Game\src\Missiles\MissMode.cpp
// D2R-only missile hit (MissMode.cpp). 0x1403BA560 decides: 0 gives the missile the game's new cast id (D2RCore)
// and 4; anything but 1 gives 1; with no unit, 10. A unit the game's next-hit table (+0x1AA80) lets through for the
// missile's cast takes its owner's hit damage (0x140465420) with the record's hit and result flags
// (MISSMODE_SetDamageFlags); a non-hireling monster also gets the missile's stat 0x78 added to its stat 0x1F (not
// below 0). The first successful hit raises event 15 and sets the missile's +0x1C bit 4. The unit is then entered
// in the next-hit table until the missile ends, with the owner (or -1 / type 6) and the skill. Shape after the
// verified MissMode hits 0x140467AA0 and 0x140466EA0.
#include "D2Assert.h"

struct D2UnitStrc;

struct NextHitTableStrc
{
    char _unk0x00[8];
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x170 - 0x107];
    int dwGameFrame;                                 // +0x170
    char _unk0x174[0x1AA80 - 0x174];
    NextHitTableStrc tNextHit;                       // +0x1AA80
};

struct D2MissilesTxt
{
    char _unk0x00[0xD0];
    unsigned int dwHitFlags;                         // +0xD0
    unsigned short wResultFlags;                     // +0xD4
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
    int _unk0x118[11];
    int nEffectParam;                                // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
    bool bEffectEnabled;                             // +0x148
    unsigned char nConvType;                         // +0x149
    char _unk0x14A[0x2];
    int dwConvPct;                                   // +0x14C
    int _unk0x150[2];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nMissileId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BA560(D2UnitStrc* pMissile, D2UnitStrc* pOwner, D2UnitStrc* pTarget);   // 0x00000001403BA560
int sub_0000000143E2B64C_Unknown(D2GameStrc* pGame);
void sub_0000000143E2B652_Unknown(D2UnitStrc* pUnit, int nCastId);
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
int sub_0000000140324A50(NextHitTableStrc* pTable, int nCastId, int nTargetId, int nTargetType, int nGameFrame);   // 0x0000000140324A50
void sub_0000000140324820(NextHitTableStrc* pTable, int nCastId, int nTargetId, int nTargetType, int nGameFrame, int nDelay, int nAttackerType, int nAttackerId, int nHitParam);   // 0x0000000140324820
void sub_0000000140465420(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x0000000140465420
void MISSMODE_SetDamageFlags(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x0000000140462E40
unsigned int MONSTERS_GetHirelingAct(D2UnitStrc* pUnit);   // 0x00000001403AF240
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
int MISSILE_GetDataField1C(D2UnitStrc* pMissile);   // 0x00000001403BB080
void sub_00000001403BD3D0(D2UnitStrc* pMissile, int nValue);   // 0x00000001403BD3D0
void sub_000000014044D570(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pOther, D2DamageStrc* pDamage);   // 0x000000014044D570
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int MISSILE_GetFramesLeft(const D2UnitStrc* pMissile);   // 0x00000001403BB1E0

// 0x0000000140460180
int sub_0000000140460180(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    switch (sub_00000001403BA560(pMissile, pOwner, pUnit))
    {
    case 0:
        sub_0000000143E2B652_Unknown(pMissile, sub_0000000143E2B64C_Unknown(pGame));
        return 4;
    case 1:
        break;
    default:
        return 1;
    }

    if (pUnit)
    {

        const int nGameFrame = pGame->dwGameFrame;
        const int nUnitType = UNITS_GetUnitType(pUnit);
#line 5138 "D2Game\\src\\Missiles\\MissMode.cpp"
        const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
        const int nCastId = GetUnitCastId(pMissile);
        if (sub_0000000140324A50(&pGame->tNextHit, nCastId, nUnitId, nUnitType, nGameFrame))
        {

            D2DamageStrc damage = {};
            sub_0000000140465420(pGame, pOwner, pMissile, pUnit, &damage);
#line 5147 "D2Game\\src\\Missiles\\MissMode.cpp"
            if (const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__)))
            {
                damage.dwHitFlags |= pMissilesTxtRecord->dwHitFlags;
                damage.wResultFlags |= pMissilesTxtRecord->wResultFlags;
            }

            MISSMODE_SetDamageFlags(pGame, pMissile, pUnit, &damage);
            if (UNITS_GetUnitType(pUnit) == 1 && !MONSTERS_GetHirelingAct(pUnit))
            {
                const int nBonus = STATLIST_UnitGetStatValue(pMissile, 0x78, 0);
                if (nBonus)
                {
                    int nValue = STATLIST_UnitGetStatValue(pUnit, 0x1F, 0) + nBonus;
                    if (nValue < 0)
                    {
                        nValue = 0;
                    }

                    STATLIST_SetUnitStat(pUnit, 0x1F, nValue, 0);
                }
            }

            if (!(MISSILE_GetDataField1C(pMissile) & 4) && (damage.wResultFlags & 1))
            {
                sub_000000014044D570(pGame, 15, pOwner, pUnit, &damage);
                sub_00000001403BD3D0(pMissile, MISSILE_GetDataField1C(pMissile) | 4);
            }

            const int nSkillId = sub_00000001403BC450(pMissile);
            int nOwnerId;
            int nOwnerType;
            if (pOwner)
            {
#line 5166 "D2Game\\src\\Missiles\\MissMode.cpp"
                nOwnerId = UNITS_GetUnitId(pOwner, __FILE__, __LINE__);
                nOwnerType = UNITS_GetUnitType(pOwner);
            }
            else
            {
                nOwnerId = -1;
                nOwnerType = 6;
            }

            const int nDelay = MISSILE_GetFramesLeft(pMissile) + 1;
            const int nFrame = pGame->dwGameFrame;
            const int nType = UNITS_GetUnitType(pUnit);
#line 5164 "D2Game\\src\\Missiles\\MissMode.cpp"
            const int nId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
            const int nCast = GetUnitCastId(pMissile);
            sub_0000000140324820(&pGame->tNextHit, nCast, nId, nType, nFrame, nDelay, nOwnerType, nOwnerId, nSkillId);
        }
    }

    return 10;
}
