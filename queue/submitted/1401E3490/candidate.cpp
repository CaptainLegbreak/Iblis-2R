// Whether a widget may take what the player holds: yes when nothing is held, or when it already shows that item.
struct Unit
{
    int nType;                              // 0x00
    int nId;                                // 0x04
};
extern void* g_0000000141DEBBA0;   // 0x0000000141DEBBA0
// iblis: differs the same object, seen through the types this unit names
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
// 0x0000000140133DC0
static __declspec(noinline) void* sub_0000000140133DC0()
{
    return g_0000000141DEBBA0;
}
inline int GetUnitId(const Unit* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->nId;
}
struct Widget_1401E3490
{
    char pad000[0x600];
    Unit* pUnit;                            // 0x600
};

// 0x00000001401E3490
bool sub_00000001401E3490(const Widget_1401E3490* pWidget)
{
    const Unit* pHeld = static_cast<const Unit*>(sub_0000000140133DC0());
    return !pHeld || GetUnitId(pHeld) == GetUnitId(pWidget->pUnit);
}
