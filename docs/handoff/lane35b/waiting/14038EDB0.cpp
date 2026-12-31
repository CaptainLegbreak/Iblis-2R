// The Debug build's source for this function (Iblis-2R-Debug 0x140E880C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include <cstring>
#include "D2Assert.h"
namespace dbg_1409E8C20 {
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C20(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionX >> 16);
}
#undef _wassert
}
namespace dbg_1409E8C70 {
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C70(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionY >> 16);
}
#undef _wassert
}
namespace dbg_1409F7650 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct Object_1409F7650_1;
struct Object_1409F7650_2;
struct Object_1409F7650_2
{
    char _unk0x00[0x10];
    unsigned char n10;                      // 0x10
};
struct Object_1409F7650_1
{
    int n00;                                // 0x00
    int n04;                                // 0x04
};
struct UNIT
{
    int eType;                          // 0x00
    char _unk0x04[0x34];
    Object_1409F7650_2* pDynamicPath;   // 0x38
};

static __forceinline int sub_00000001409E8C20(void* a0) { return dbg_1409E8C20::sub_00000001409E8C20((void*)a0); }
static __forceinline int sub_00000001409E8C70(void* a0) { return dbg_1409E8C70::sub_00000001409E8C70((void*)a0); }

static __forceinline void UNITS_GetCoords(UNIT* pArg1, Object_1409F7650_1* pctGamePoint)
{
    UNIT* ptUnit = pArg1;
    D2_ASSERT(ptUnit);
    D2_ASSERT(pctGamePoint);
    Object_1409F7650_2* pLocal1;
    switch (ptUnit->eType)
    {
    case 2:
    case 4:
    case 5:
        pLocal1 = ptUnit->pDynamicPath;
        memcpy(pctGamePoint, (const void*)(&pLocal1->n10), 8);
        return;
    }
    if (ptUnit->pDynamicPath)
    {
        pctGamePoint->n00 = sub_00000001409E8C20(ptUnit->pDynamicPath);
        pctGamePoint->n04 = sub_00000001409E8C70(ptUnit->pDynamicPath);
        return;
    }
    pctGamePoint->n00 = 0;
    pctGamePoint->n04 = 0;
}
#undef BC_ASSERT
}
namespace dbg_140CA80A0 {
struct Object_140CA80A0;
struct Object_140CA80A0
{
    char _unk0x00[0x38];
    void* p38;                              // 0x38
};

static __forceinline void* sub_0000000140CA80A0(Object_140CA80A0* pArg1)
{
    pArg1->p38 = nullptr;
    return pArg1;
}

}
namespace dbg_140CA3EF0 {
struct Object_140CA80A0;
struct Object_140CA80A0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    short _unk0x32;
    int _unk0x34;
    void* _unk0x38[1];
};

struct D2UnitStrc;
struct D2UnkMonCreateStrc;
__declspec(noalias) D2UnitStrc* sub_00000001403E3D80(D2UnkMonCreateStrc*);   // 0x00000001403E3D80
static __forceinline void* Call_sub_00000001403E3D80(void* a0) { return (void*)sub_00000001403E3D80((D2UnkMonCreateStrc*)a0); }
static __forceinline void* sub_0000000140CA80A0(Object_140CA80A0* a0) { return (void*)dbg_140CA80A0::sub_0000000140CA80A0((dbg_140CA80A0::Object_140CA80A0*)a0); }

static __forceinline void* sub_0000000140CA3EF0(void* pArg1, void* pArg2, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7, unsigned short nArg8)
{
    Object_140CA80A0 tLocal1;
    sub_0000000140CA80A0(&tLocal1);
    tLocal1.n20 = 0;
    tLocal1.n18 = nArg5;
    tLocal1.n1C = nArg6;
    tLocal1.p08 = pArg2;
    tLocal1.n2C = nArg7;
    tLocal1.p00 = pArg1;
    tLocal1.p10 = nullptr;
    tLocal1.n30 = nArg8;
    tLocal1.n24 = nArg3;
    tLocal1.n28 = nArg4;
    return (void*)Call_sub_00000001403E3D80(&tLocal1);
}

}
namespace dbg_140CA41B0 {
struct Object_140CA80A0;
struct Object_140CA80A0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    short _unk0x32;
    int _unk0x34;
    void* _unk0x38[1];
};

struct D2UnitStrc;
struct D2UnkMonCreateStrc;
__declspec(noalias) D2UnitStrc* sub_00000001403E3D80(D2UnkMonCreateStrc*);   // 0x00000001403E3D80
static __forceinline void* Call_sub_00000001403E3D80(void* a0) { return (void*)sub_00000001403E3D80((D2UnkMonCreateStrc*)a0); }
static __forceinline void* sub_0000000140CA80A0(Object_140CA80A0* a0) { return (void*)dbg_140CA80A0::sub_0000000140CA80A0((dbg_140CA80A0::Object_140CA80A0*)a0); }

static __forceinline void* sub_0000000140CA41B0(void* pArg1, void* pArg2, int nArg3, int nArg4, int nArg5, int nArg6, unsigned short nArg7)
{
    Object_140CA80A0 tLocal1;
    sub_0000000140CA80A0(&tLocal1);
    tLocal1.n20 = 0;
    tLocal1.n18 = nArg5;
    tLocal1.n1C = nArg6;
    tLocal1.p08 = pArg2;
    tLocal1.n2C = -1;
    tLocal1.p00 = pArg1;
    tLocal1.p10 = nullptr;
    tLocal1.n30 = nArg7;
    tLocal1.n24 = nArg3;
    tLocal1.n28 = nArg4;
    return (void*)Call_sub_00000001403E3D80(&tLocal1);
}

}
struct D2CoordStrc;
struct ROOM;
struct UNIT;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

static __forceinline void UNITS_GetCoords(UNIT* a0, D2CoordStrc* a1) { dbg_1409F7650::UNITS_GetCoords((dbg_1409F7650::UNIT*)a0, (dbg_1409F7650::Object_1409F7650_1*)a1); }
struct D2ActiveRoomStrc;
struct D2UnitStrc;
__declspec(noalias) D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);   // 0x0000000140237CA0
static __forceinline ROOM* Call_UNITS_GetRoom(UNIT* a0) { return (ROOM*)UNITS_GetRoom((D2UnitStrc*)a0); }
__declspec(noalias) void COLLISION_FindFreeSpotNear(void*, void*, int, int, void*);   // 0x0000000140265C40
static __forceinline void* sub_0000000140CA3EF0(void* a0, void* a1, int a2, int a3, int a4, int a5, int a6, unsigned short a7) { return (void*)dbg_140CA3EF0::sub_0000000140CA3EF0((void*)a0, (void*)a1, a2, a3, a4, a5, a6, (unsigned short)a7); }
static __forceinline void* sub_0000000140CA41B0(void* a0, void* a1, int a2, int a3, int a4, int a5, unsigned short a6) { return (void*)dbg_140CA41B0::sub_0000000140CA41B0((void*)a0, (void*)a1, a2, a3, a4, a5, (unsigned short)a6); }

// 0x000000014038EDB0
void OBJMODE_SpawnTrapMonster(void* pArg1, void* pArg2, short nArg3)
{
    D2CoordStrc tLocal1;
    UNITS_GetCoords((UNIT*)pArg2, &tLocal1);
    int nLocal2 = nArg3;
    void* pLocal3 = sub_0000000140CA41B0(pArg1, Call_UNITS_GetRoom((UNIT*)pArg2), tLocal1.nX, tLocal1.nY, nLocal2, 1, 136);
    if (!pLocal3)
    {
        void* pLocal4;
        COLLISION_FindFreeSpotNear(Call_UNITS_GetRoom((UNIT*)pArg2), &tLocal1, 0, 0x3F11, &pLocal4);
        if (pLocal4)
            sub_0000000140CA3EF0(pArg1, pLocal4, tLocal1.nX, tLocal1.nY, nArg3, 1, 3, 8);
    }
}
