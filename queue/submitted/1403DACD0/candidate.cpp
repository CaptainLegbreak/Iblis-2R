#include <tuple>
struct D2UnitStrc;
typedef void (*StateFn)(void* pUnit, int nState, unsigned int nOn);
extern  StateFn g_0000000141574260[];   // 0x0000000141574260
extern void* const g_00000001416469D0[];   // 0x00000001416469D0
void sub_00000001403DABF0(void* pUnit, int nState, unsigned char nOn);   // 0x00000001403DABF0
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
void sub_00000001402EF4D0(D2UnitStrc* pUnit, MinionFunction* pFunction);   // 0x00000001402EF4D0

inline void Each(D2UnitStrc* pUnit, MinionCallback pfn, int nState)
{
    MinionBind tBind;
    tBind.pfFunction = pfn;
    tBind.tArgs.bOn = false; tBind.tArgs.nState = nState;
    MinionFunction tFunction(tBind);
    sub_00000001402EF4D0(pUnit, &tFunction);
}
inline void UMOD_Call(D2UnitStrc* pUnit, int nUMod)
{
    if (g_0000000141574260[nUMod])
        g_0000000141574260[nUMod](pUnit, nUMod, 1);
}
inline void Apply(D2UnitStrc* pUnit, int nUMod)
{
    if (g_0000000141574260[nUMod])
        g_0000000141574260[nUMod](pUnit, nUMod, 1);
}
inline void EachUMod(D2UnitStrc* pUnit, int nUMod)
{
    Each(pUnit, sub_00000001403DABF0, nUMod);
}
inline void EachRef(D2UnitStrc* pUnit, MinionCallback pfn, const int& nState, bool bOn)
{
    MinionBind tBind;
    tBind.pfFunction = pfn;
    tBind.tArgs.bOn = bOn; tBind.tArgs.nState = nState;
    MinionFunction tFunction(tBind);
    sub_00000001402EF4D0(pUnit, &tFunction);
}
struct D2MonsterDataStrc
{
    char p000[0x20];
    unsigned char nUMods[10];               // 0x020
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x010
};
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}
inline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    return pUnit->pMonsterData;
}
inline unsigned char* MONSTERS_GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return nullptr;
    return pData->nUMods;
}

// Gives the unit and each of its minions what the modifiers it has bring.
// 0x00000001403DACD0
void sub_00000001403DACD0(D2UnitStrc* pUnit)
{
    unsigned char* pUMods = MONSTERS_GetUMods(pUnit);
    if (!pUMods)
        return;
    
    for (int i = 0; i < 9; ++i)
    {
        int nModifier = pUMods[i];
        int& nUMod = nModifier;
        if (!nUMod)
            break;
        if (g_0000000141574260[nUMod])
            g_0000000141574260[nUMod](pUnit, nUMod, 1);
        Each(pUnit, sub_00000001403DABF0, nUMod);
    }
}
