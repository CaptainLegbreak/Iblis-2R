#include <tuple>
struct D2UnitStrc;
typedef void (*StateFn)(void* pUnit, int nState, unsigned int nOn);
extern StateFn g_0000000141574260[];   // 0x0000000141574260
extern void* const g_00000001416469D0[];   // 0x00000001416469D0
struct Placeholder
{
};
struct A0 { bool bOn; }; struct A1 : A0 { int nState; }; struct BoundArgs : A1 { Placeholder tUnit; };
typedef void (*MinionCallback)(void* pUnit, int nState, unsigned char nOn);
struct MinionBind
{
    MinionBind() {}
    MinionCallback pfFunction;              // 0x00
    BoundArgs tArgs;                        // 0x08
};
struct MinionFunction
{
    void* const* pVTable;                   // 0x00
    MinionBind tBind;                       // 0x08
    void* pUnused;                          // 0x20

    MinionFunction(const MinionBind& tFrom)
    {
        tBind.pfFunction = tFrom.pfFunction;
        tBind.tArgs = tFrom.tArgs;
        pVTable = g_00000001416469D0;
    }
};
void sub_00000001403DABF0(void* pUnit, int nState, unsigned char nOn);   // 0x00000001403DABF0
void sub_00000001402EF4D0(D2UnitStrc* pUnit, MinionFunction* pFunction);   // 0x00000001402EF4D0

inline void Each(D2UnitStrc* pUnit, MinionCallback pfn, int nState)
{
    MinionBind tBind;
    tBind.pfFunction = pfn;
    tBind.tArgs.bOn = false; tBind.tArgs.nState = nState;
    MinionFunction tFunction(tBind);
    sub_00000001402EF4D0(pUnit, &tFunction);
}
struct PlayerData_1403DACD0
{
    char pad00[0x20];
    unsigned char aStates[9];               // 0x20
};
struct Unit_1403DACD0
{
    int dwUnitType;                         // 0x00
    char pad04[0x10 - 0x04];
    PlayerData_1403DACD0* pPlayerData;       // 0x10
};
inline const unsigned char* GetStates_1403DACD0(Unit_1403DACD0* pUnit)
{
    const unsigned char* pStates = nullptr;
    if (pUnit->pPlayerData)
        pStates = pUnit->pPlayerData->aStates;
    return pStates;
}

// Turns the monster's own states on for it and for each of its minions.
// 0x00000001403DACD0
void sub_00000001403DACD0(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    if (reinterpret_cast<Unit_1403DACD0*>(pUnit)->dwUnitType == 1)
    {
        const unsigned char* pStates = GetStates_1403DACD0(reinterpret_cast<Unit_1403DACD0*>(pUnit));
        if (pStates)
        {
            for (long long i = 0; i < 9; ++i)
            {
                const int nState = pStates[i];
                if (!nState)
                    break;
                if (g_0000000141574260[nState])
                    g_0000000141574260[nState](pUnit, nState, 1);
                Each(pUnit, sub_00000001403DABF0, nState);
            }
        }
    }
}
