#include <tuple>
struct D2UnitStrc;
typedef void (*StateFn)(void* pUnit, int nState, unsigned int nOn);
extern StateFn g_0000000141574260[];   // 0x0000000141574260
extern const int g_0000000141574488[4];   // 0x0000000141574488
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
// Turns the four states on for the unit and for each of its minions.
// 0x00000001403DAC10
void sub_00000001403DAC10(D2UnitStrc* pUnit)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        const int nState = g_0000000141574488[i];

        if (g_0000000141574260[nState])
            g_0000000141574260[nState](pUnit, nState, 1);
        Each(pUnit, sub_00000001403DABF0, nState);
    }
}
