// 0x0000000140448C00  MONSTERMODE_ApplyStatRegen
// Adapted from Iblis-Codex MONSTERMODE_ApplyStatRegen (1.14d, Source/D2Game/MONSTER/MonsterMode.cpp) and D2MOO (MIT).
// D2R adds a call before the prevent-heal check, clears the last hit class through a setter and fires the unit
// events with a type-erased callback (empty here, destroyed after each call, as in queue/matched/14044F2E0).
using Size = unsigned long long;

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x000[0x170];
    int dwGameFrame;                                 // +0x170
};

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(struct DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();             // 0x00000001412063C0

struct D2UnitEventCallableStrc
{
    virtual void Destroy(bool bFree) = 0;
};

struct D2UnitEventCallback
{
    Size nTagged;                                    // the inline callable's vtable, or a heap callable | 1
    int aStorage[8];

    __forceinline D2UnitEventCallback() : nTagged(1)
    {
        for (int i = 0; i < 8; ++i) aStorage[i] = 0;
    }

    __forceinline D2UnitEventCallableStrc* Get()
    {
        return (nTagged & 1) ? reinterpret_cast<D2UnitEventCallableStrc*>(nTagged & ~1ull) : reinterpret_cast<D2UnitEventCallableStrc*>(this);
    }

    __forceinline ~D2UnitEventCallback()
    {
        if (D2UnitEventCallableStrc* pCallable = Get())
        {
            pCallable->Destroy(false);
            if (nTagged & 1)
            {
                DamageAllocator* pAllocator = FOG_GetAllocator();
                void (*pfFree)(DamageAllocator*, void*) = pAllocator->pVTable->pfFree;
                pfFree(pAllocator, Get());
            }
        }
    }
};

extern "C" int __cdecl abs(int nValue);

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATES_CheckStateMaskLifeOnUnit(D2UnitStrc* pUnit);   // 0x0000000140335E80
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
void sub_00000001404288A0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404288A0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
unsigned char sub_0000000140588CE0(D2UnitStrc* pUnit);   // 0x0000000140588CE0
void sub_0000000140539270(D2UnitStrc* pUnit, unsigned char nHpPercent);   // 0x0000000140539270
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
void sub_000000014034E340(D2UnitStrc* pUnit, int nHitClass);   // 0x000000014034E340
int sub_00000001402F6E20(D2StatListStrc* pStatList);   // 0x00000001402F6E20
int sub_00000001402F6E30(D2StatListStrc* pStatList);   // 0x00000001402F6E30
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void sub_000000014044DB20_KillUnit(D2GameStrc* pGame, D2UnitStrc* pVictim, D2UnitStrc* pKiller, int nFlag);   // 0x000000014044DB20
void sub_00000001405881E0(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pOther, void* pArg5, D2UnitEventCallback* pCallback);   // 0x00000001405881E0
// iblis: differs the fourth argument is the other unit here (r9 takes the 64-bit killer / victim pointer)

// 0x0000000140448C00
void MONSTERMODE_ApplyStatRegen(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    int nRegen = STATLIST_UnitGetStatValue(pUnit, 74, 0);
    if (STATES_CheckStateMaskLifeOnUnit(pUnit))
    {
        nRegen -= STATLIST_GetUnitBaseStat(pUnit, 74, 0);
    }

    sub_00000001404288A0(pGame, pUnit);

    if (STATES_CheckState(pUnit, 52) && nRegen >= 0)
    {
        return;
    }

    EVENT_SetEvent(pGame, pUnit, 3, pGame->dwGameFrame + 1, 0, 0, 0);
    if (!nRegen)
    {
        EVENT_DeleteEvent(pGame, pUnit, 3, 0);
        return;
    }

    int nHitpoints = STATLIST_UnitGetStatValue(pUnit, 6, 0);
    const int nMaxHp = STATLIST_GetMaxLifeFromUnit(pUnit);
    if (nRegen < 0 && nHitpoints < 0x100)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        if (!pRoom || sub_00000001402F0750(pRoom))
        {
            return;
        }
    }

    nHitpoints += nRegen;
    if (nHitpoints > nMaxHp)
    {
        EVENT_DeleteEvent(pGame, pUnit, 3, 0);
        nHitpoints = nMaxHp;
    }

    if (nHitpoints < 1)
    {
        nHitpoints = 0;
    }

    STATLIST_SetUnitStat(pUnit, 6, nHitpoints, 0);

    const unsigned char nOldPercent = STATLIST_UnitGetStatValue(pUnit, 0x160, 0);
    const unsigned char nNewPercent = sub_0000000140588CE0(pUnit);
    if (abs(nOldPercent - nNewPercent) > 4)
    {
        sub_0000000140539270(pUnit, nNewPercent);
        STATLIST_SetUnitStat(pUnit, 0x160, nNewPercent, 0);
    }

    if (nHitpoints || !UNITS_GetUnitMode(pUnit) || UNITS_GetUnitMode(pUnit) == 12)
    {
        return;
    }

    D2StatListStrc* pStatList = nullptr;
    int nStates[2];
    nStates[0] = 2;
    nStates[1] = 62;
    for (long long i = 0; i < 2; ++i)
    {
        if (pStatList)
        {
            break;
        }
        pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, nStates[i]);
    }

    sub_000000014034E340(pUnit, 0);

    D2UnitStrc* pKiller = nullptr;
    if (pStatList)
    {
        const int nOwnerGUID = sub_00000001402F6E20(pStatList);
        const int nOwnerType = sub_00000001402F6E30(pStatList);
        pKiller = SUNIT_GetServerUnit(pGame, nOwnerType, nOwnerGUID);
    }

    if (STATES_CheckState(pUnit, 54))
    {
        STATES_ToggleState(pUnit, 92, 1);
        return;
    }

    sub_000000014044DB20_KillUnit(pGame, pUnit, pKiller, 1);
    {
        D2UnitEventCallback tCallback;
        sub_00000001405881E0(pGame, 10, pUnit, pKiller, nullptr, &tCallback);
    }
    if (pKiller)
    {
        D2UnitEventCallback tCallback;
        sub_00000001405881E0(pGame, 9, pKiller, pUnit, nullptr, &tCallback);
    }
}
