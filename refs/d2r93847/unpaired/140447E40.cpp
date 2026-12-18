// 0x0000000140447E40  Source/D2Game/Monster/MonsterMode.cpp
// Adapted from Iblis-Codex MONSTERMODE_ApplyDeathAreaDamage (1.14d 0x005A6DF0). D2R walks the room's units through
// the accessors, uses its 0x180-byte damage record (layout from the verified 0x1405202B0) and swaps the unit's cast
// id around the damage (two calls D2RLoader redirected to D2RCore, as in the verified 0x140438670).
struct D2UnitStrc;
struct D2GameStrc;
struct D2ActiveRoomStrc;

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
        if (!((unsigned long long)nCapacity & 0x8000000000000000ull))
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
    int aFieldsBeforeList0[4];
    int nTickCount;                                  // +0x18
    int aFieldsBeforeList1[9];
    DamageList damageList;
    int aFieldsAfterList[16];
    DamageCallbackStorage callback;
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFD90
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);   // 0x000000014034B4A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int DRLG_UnitEdgeDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140324FC0
int sub_0000000140350550(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2, int nMask);   // 0x0000000140350550
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
int sub_0000000140447FA7_Unknown(D2GameStrc* pGame);
void sub_0000000140447FB1_Unknown(D2UnitStrc* pUnit, int nCastId);
void sub_000000014044DF10(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014044DF10
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x000000014044CE80
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014044A9B0

// 0x0000000140447E40
void MONSTERMODE_ApplyDeathAreaDamage(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    for (D2UnitStrc* pTarget = sub_00000001402EFD90_GetFirstUnit(UNITS_GetRoom(pUnit)); pTarget; pTarget = sub_000000014034B4A0_GetRoomNext(pTarget))
    {
        if (UNITS_GetUnitType(pTarget) == 0 && UNITS_GetUnitMode(pTarget) != 17
            && DRLG_UnitEdgeDistance(pUnit, pTarget) <= 2
            && !sub_0000000140350550(pTarget, pUnit, 0x3C01))
        {
            D2DamageStrc damage{};
            damage.nTickCount = STATLIST_UnitGetStatValue(pTarget, 6, 0) >> 5;
            damage.wResultFlags = 1;
            if (!STATES_CheckState(pTarget, 54))
            {
                damage.wResultFlags |= 4;
            }

            const int nOldCastId = GetUnitCastId(pUnit);
            sub_0000000140447FB1_Unknown(pUnit, sub_0000000140447FA7_Unknown(pGame));
            sub_000000014044DF10(pGame, pUnit, pTarget, &damage);
            SUNITDMG_ExecuteEvents(pGame, pUnit, pTarget, 1, &damage);
            SUNITDMG_ExecuteMissileDamage(pGame, pUnit, pTarget, &damage);
            sub_0000000140447FB1_Unknown(pUnit, nOldCastId);
        }
    }
}
