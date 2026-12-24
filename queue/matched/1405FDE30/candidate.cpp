// Refreshes a unit's view state: copies its current value, sums its offsets, notes whether it is the selected
// unit, resets its input, and, when the feature is on and the mode allows, moves the mode to 7 (4 offline).
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Unit_1405FDE30;
struct Point_1405FDE30
{
    int x, y;
};
inline Point_1405FDE30 operator+(const Point_1405FDE30& a, const Point_1405FDE30& b)
{
    Point_1405FDE30 tSum = { a.x + b.x, a.y + b.y };
    return tSum;
}
struct Selection_1405FDE30
{
    char pad0x000[0x178];
    Unit_1405FDE30* pSelected;              // 0x178
};
struct UI
{
    char pad0x00[0xD0];
    Selection_1405FDE30* group;        // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Unit_1405FDE30
{
    char pad0x000[0x578];
    bool bSelected;                         // 0x578
    bool bDirty;                            // 0x579
    char pad0x57A[0x96];
    int nValue610;                          // 0x610
    char pad0x614[0xD8];
    int nValue6EC;                          // 0x6EC
    char pad0x6F0[0x98];
    Point_1405FDE30 tOffset;                // 0x788
    char pad0x790[0x1B8];
    Point_1405FDE30 tBase;                  // 0x948
    Point_1405FDE30 tMove;                  // 0x950
    char pad0x958[0x68];
    Point_1405FDE30 tExtra;                 // 0x9C0
    char pad0x9C8[0x78];
    char aInput[1];                         // 0xA40
};

struct ModeInfo_1405FDE30
{
    int nKind;                              // 0x00
    char pad0x04[0x14];
};
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
extern float g_0000000141DEBBB0;   // 0x0000000141DEBBB0
extern ModeInfo_1405FDE30 g_00000001418FAD80[];   // 0x00000001418FAD80
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

void sub_00000001405F88A0(void* p);   // 0x00000001405F88A0
// iblis: differs this unit declares it on its own view of the same types
void sub_0000000140134D90();   // 0x0000000140134D90

// 0x00000001405FDE30
// non-original: __restrict, gives the original's order of loads and stores
bool sub_00000001405FDE30(Unit_1405FDE30* __restrict pUnit)
{
    pUnit->nValue610 = pUnit->nValue6EC;
    Point_1405FDE30 tSum = pUnit->tMove + pUnit->tBase + pUnit->tExtra;
    UI* pUI = g_0000000141E076A8;
    pUnit->tOffset.y = tSum.y;
    pUnit->tOffset.x = tSum.x;
    pUnit->bDirty = true;
    pUnit->bSelected = pUI->group->pSelected == pUnit;
    sub_00000001405F88A0(pUnit->aInput);
    if (g_0000000141DEBB2C && g_0000000141DEBBA8 != 4 && g_00000001418FAD80[g_0000000141DEBBA8].nKind != 4)
    {
        g_0000000141DEBBB0 = 0.0f;
        g_0000000141DEBBA8 = 7;
        if (!(*(bool*)&g_0000000141DCF25F))
        {
            g_0000000141DEBBA8 = 4;
            // non-original: compiler barrier, keeps the two writes of the mode apart
            _ReadWriteBarrier();
        }
        sub_0000000140134D90();
    }
    return true;
}
