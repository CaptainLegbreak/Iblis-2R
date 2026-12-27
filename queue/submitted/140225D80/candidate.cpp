// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140264910
{

struct CollisionGrid_140263330
{
    int nSubtileX;                  // 0x00
    int nSubtileY;                  // 0x04
    int nWidth;                     // 0x08
    char _unk0x0C[0x14];
    unsigned short* pMask;          // 0x20
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x38];
    CollisionGrid_140263330* pCollisionGrid;   // 0x38
};

struct Rect_140264910
{
    int nLeft;      // 0x00
    int nTop;       // 0x04
    int nRight;     // 0x08
    int nBottom;    // 0x0C

    Rect_140264910() {}
};

D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
void sub_00000001402636B0(D2ActiveRoomStrc* pRoom, Rect_140264910* pRect, int nMask);   // 0x00000001402636B0
void sub_0000000140264BB0(D2ActiveRoomStrc*room,int x,int y,unsigned mask);   // 0x0000000140264BB0

// Clears collision flags around a subtile in the given pattern: 1 is the subtile alone, 2 is handed to the
// pattern helper, 3 is the 3x3 block around it.
// 0x0000000140264910
static __declspec(noinline) void sub_0000000140264910(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask)
{
    if (!pRoom)
        return;

    switch (nPattern)
    {
    case 0:
        return;
    case 1:
    {
        D2ActiveRoomStrc* pFound = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
        if (pFound)
        {
            CollisionGrid_140263330* pGrid = pFound->pCollisionGrid;
            if (pGrid && pGrid->pMask)
            {
                const long long nIndex = static_cast<long long>(nX - pGrid->nSubtileX) + (nY - pGrid->nSubtileY) * pGrid->nWidth;
                pGrid->pMask[nIndex] &= ~nMask;
            }
        }
        break;
    }
    case 2:
        sub_0000000140264BB0(pRoom, nX, nY, nMask);
        break;
    case 3:
    {
        Rect_140264910 tRect;
        tRect.nLeft = nX - 1;
        tRect.nRight = nX + 1;
        tRect.nTop = nY - 1;
        tRect.nBottom = nY + 1;
        sub_00000001402636B0(pRoom, &tRect, nMask);
        break;
    }
    }
}

template<class A0, class A1, class A2, class A3, class A4> __forceinline void Call(A0&& a0, A1&& a1, A2&& a2, A3&& a3, A4&& a4)
{
    sub_0000000140264910((D2ActiveRoomStrc*)a0, (int)a1, (int)a2, (int)a3, (int)a4);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x1409E92C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1409F3CD0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
struct ROOM;
struct UNIT;
struct Object_1409E92C0;
struct D2CoordinateStrc
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
struct Object_1409E92C0
{
    unsigned int n00;                   // 0x00
    unsigned int n04;                   // 0x04
    char _unk0x08[0x18];
    void* p20;                          // 0x20
    char _unk0x28[0x18];
    void* p40;                          // 0x40
    char _unk0x48[0x10];
    int n58;                            // 0x58
    int n5C;                            // 0x5C
    int n60;                            // 0x60
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
struct D2ActiveRoomStrc;
static __forceinline void Ask_sub_0000000140264910(D2ActiveRoomStrc* a0, int a1, int a2, int a3, int a4) { ::Known_140264910::Call(a0, a1, a2, a3, a4); }
static __forceinline void Call_sub_0000000140264910(void* a0, int a1, int a2, int a3, int a4) { Ask_sub_0000000140264910((D2ActiveRoomStrc*)a0, a1, a2, a3, a4); }
struct Room;
void COLLISION_ResetMaskWithPattern(Room*, int, int, int, int);   // 0x00000001402649E0
static __forceinline void Call_COLLISION_ResetMaskWithPattern(ROOM* a0, int a1, int a2, int a3, int a4) { COLLISION_ResetMaskWithPattern((Room*)a0, a1, a2, a3, a4); }
void sub_0000000140A36360(void*, int, int, int, int);   // 0x0000000140264680
// iblis: differs the debug build's source gives it this prototype
struct Room;
void COLLISION_SetMaskWithPattern(Room*, int, int, int, int);   // 0x0000000140264740
static __forceinline void Call_COLLISION_SetMaskWithPattern(void* a0, int a1, int a2, int a3, int a4) { COLLISION_SetMaskWithPattern((Room*)a0, a1, a2, a3, a4); }

// 0x0000000140225D80
void PATH_SetFootprintCollisionMask(void* pArg1, int nArg2)
{
    Object_1409E92C0* pLocal1 = (Object_1409E92C0*)pArg1;
    D2CoordinateStrc tCenter = { (unsigned short)(pLocal1->n00 >> 16), (unsigned short)(pLocal1->n04 >> 16) };
    if (pLocal1->p20)
    {
        if (UnitGetType((UNIT*)pLocal1->p40) == 3)
        {
            Call_sub_0000000140264910(pLocal1->p20, tCenter.nX, tCenter.nY, pLocal1->n58, pLocal1->n60);
        }
        else
        {
            Call_COLLISION_ResetMaskWithPattern((ROOM*)pLocal1->p20, tCenter.nX, tCenter.nY, pLocal1->n5C, pLocal1->n60);
        }
    }
    pLocal1->n60 = nArg2;
    if (pLocal1->p20)
    {
        if (UnitGetType((UNIT*)pLocal1->p40) == 3)
        {
            sub_0000000140A36360(pLocal1->p20, tCenter.nX, tCenter.nY, pLocal1->n58, pLocal1->n60);
            return;
        }
        Call_COLLISION_SetMaskWithPattern(pLocal1->p20, tCenter.nX, tCenter.nY, pLocal1->n5C, pLocal1->n60);
    }
}
