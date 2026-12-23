// Refreshes a unit's view state: copies its current value, sums its offsets, notes whether it is the selected
// unit, resets its input, and, when the feature is on and the mode allows, moves the mode to 7 (4 offline).
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Unit_14066D770;
struct Point_14066D770
{
    int x, y;
};
inline Point_14066D770 operator+(const Point_14066D770& a, const Point_14066D770& b)
{
    Point_14066D770 tSum = { a.x + b.x, a.y + b.y };
    return tSum;
}
struct Selection_14066D770
{
    char pad0x000[0x178];
    Unit_14066D770* pSelected;              // 0x178
};
struct UI
{
    char pad0x00[0xD0];
    Selection_14066D770* group;        // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Unit_14066D770
{
    char pad0x000[0x578];
    bool bSelected;                         // 0x578
    bool bDirty;                            // 0x579
    char pad0x57A[0x96];
    int nValue610;                          // 0x610
    char pad0x614[0xD8];
    int nValue6EC;                          // 0x6EC
    char pad0x6F0[0x98];
    Point_14066D770 tOffset;                // 0x788
    char pad0x790[0x1B8];
    Point_14066D770 tBase;                  // 0x948
    Point_14066D770 tMove;                  // 0x950
    char pad0x958[0x68];
    Point_14066D770 tExtra;                 // 0x9C0
    char pad0x9C8[0x78];
    char aInput[1];                         // 0xA40
};

struct ModeInfo_14066D770
{
    int nKind;                              // 0x00
    char pad0x04[0x14];
};
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern int g_00000001419E95C0;   // 0x00000001419E95C0
extern float g_00000001419E95C8;   // 0x00000001419E95C8
extern ModeInfo_14066D770 g_00000001419E9DF0[];   // 0x00000001419E9DF0
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
// iblis: differs this unit declares it on its own view of the same types

void sub_00000001406681E0(void* p);   // 0x00000001406681E0
// iblis: differs this unit declares it on its own view of the same types
void sub_0000000140160F80();   // 0x0000000140160F80

// 0x000000014066D770
// non-original: __restrict, gives the original's order of loads and stores
bool sub_000000014066D770(Unit_14066D770* __restrict pUnit)
{
    pUnit->nValue610 = pUnit->nValue6EC;
    Point_14066D770 tSum = pUnit->tMove + pUnit->tBase + pUnit->tExtra;
    UI* pUI = g_0000000141EF6910;
    pUnit->tOffset.y = tSum.y;
    pUnit->tOffset.x = tSum.x;
    pUnit->bDirty = true;
    pUnit->bSelected = pUI->group->pSelected == pUnit;
    sub_00000001406681E0(pUnit->aInput);
    if (g_0000000141EDADCC && g_00000001419E95C0 != 4 && g_00000001419E9DF0[g_00000001419E95C0].nKind != 4)
    {
        g_00000001419E95C8 = 0.0f;
        g_00000001419E95C0 = 7;
        if (!(*(bool*)&g_0000000141EBE4B7))
        {
            g_00000001419E95C0 = 4;
            // non-original: compiler barrier, keeps the two writes of the mode apart
            _ReadWriteBarrier();
        }
        sub_0000000140160F80();
    }
    return true;
}
