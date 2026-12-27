// The Debug build's source for this function (Iblis-2R-Debug 0x140693450) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include "D2Assert.h"
namespace dbg_140388880 {
struct sub_0000000140388880_Object
{
    long long field;    // +0x0
};

static __forceinline bool sub_0000000140388880(sub_0000000140388880_Object* pObject)
{
    return pObject->field != 0;
}

}
namespace dbg_14036B240 {
struct Object_14036B240;
struct Object_14036B240
{
    char _unk0x00[0x68];
    int n68;                            // 0x68
};

struct sub_0000000140388900_UniquePtr
{
    void* operator->();
    void* _unk0x00[1];
};
struct Settings_077F30
{
    char _unk0x00[0x68];
    int n68;                                // 0x68
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
static __forceinline bool sub_0000000140388880(void* a0) { return dbg_140388880::sub_0000000140388880((dbg_140388880::sub_0000000140388880_Object*)a0); }

// non-original: the pointer in a struct of its own decides where it is loaded
static __forceinline unsigned int sub_000000014036B240()
{
    struct { Settings_077F30* p; } t;
    t.p = g_0000000141D22448;
    if (!t.p)
        return 0xFFFFFFFF;
    const int nId = t.p->n68 == 0x7FFFFFFE ? 1 : t.p->n68 + 1;
    t.p->n68 = nId;
    return nId;
}

}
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
namespace dbg_140391D20 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                  // +0x10
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C20(void* a0) { return dbg_1409E8C20::sub_00000001409E8C20((void*)a0); }

static __forceinline int UnitGetGameX(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nX;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C20(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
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
namespace dbg_140391DF0 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x14];
    int nY;                                  // +0x14
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C70(void* a0) { return dbg_1409E8C70::sub_00000001409E8C70((void*)a0); }

static __forceinline int UnitGetGameY(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nY;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C70(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
}
namespace dbg_1409F3EF0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                          // +0x0C
};

static __forceinline unsigned int UnitGetMode(const UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->dwAnimMode;
}
#undef BC_ASSERT
}
namespace dbg_1409FB8D0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1409FB8D0;
struct Object_1409FB8D0
{
    char _unk0x00[0x5C];
    int n5C;                            // 0x5C
    int n60;                            // 0x60
};

static __forceinline bool sub_00000001409FB8D0(void* pArg1, int nArg2)
{
    Object_1409FB8D0* ptUnit = (Object_1409FB8D0*)pArg1;
    D2_ASSERT(ptUnit);
    int nLocal2 = ptUnit->n5C >> 8;
    int nLocal3 = ptUnit->n60 >> 8;
    return nLocal3 < nArg2 && nLocal2 >= nArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
struct UNIT;

static __forceinline int sub_000000014036B240() { return dbg_14036B240::sub_000000014036B240(); }
static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
void* SOUNDINST_PlaySound(int, UNIT*, int, int, unsigned char);   // 0x00000001400F0180
// iblis: differs the debug build's source gives it this prototype
struct D2UnitStrc;
D2UnitStrc* sub_00000001401111A0(D2UnitStrc*, int, int, int, int, int, int, int, int);   // 0x00000001401111A0
static __forceinline void* Call_sub_00000001401111A0(void* a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8) { return (void*)sub_00000001401111A0((D2UnitStrc*)a0, a1, a2, a3, a4, a5, a6, a7, a8); }
static __forceinline unsigned int UnitGetMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }
static __forceinline bool sub_00000001409FB8D0(void* a0, int a1) { return dbg_1409FB8D0::sub_00000001409FB8D0((void*)a0, a1); }

// 0x000000014016AD60
void* NPCMENU_StateOverlayCross(UNIT* pArg1, int nArg2, int nArg3)
{
    if (nArg3 != 0 && !UnitGetMode((UNIT const*)pArg1) && sub_00000001409FB8D0(pArg1, 4))
    {
        int nLocal1 = UnitGetGameX(pArg1);
        int nLocal2 = UnitGetGameY(pArg1);
        int nLocal3 = sub_000000014036B240();
        Call_sub_00000001401111A0(pArg1, 117, nLocal1, nLocal2, 0, 1, nLocal3, 0, 0);
        Call_sub_00000001401111A0(pArg1, 117, nLocal1 + 1, nLocal2 + 1, 0, 1, nLocal3, 0, 0);
        Call_sub_00000001401111A0(pArg1, 117, nLocal1 + 1, nLocal2 - 1, 0, 1, nLocal3, 0, 0);
        Call_sub_00000001401111A0(pArg1, 117, nLocal1 - 1, nLocal2 + 1, 0, 1, nLocal3, 0, 0);
        Call_sub_00000001401111A0(pArg1, 117, nLocal1 - 1, nLocal2 - 1, 0, 1, nLocal3, 0, 0);
        Call_sub_00000001401111A0(pArg1, 82, nLocal1, nLocal2, 0, 1, nLocal3, 0, 0);
        Call_sub_00000001401111A0(pArg1, 82, nLocal1 + 1, nLocal2 + 1, 0, 1, nLocal3, 0, 0);
        Call_sub_00000001401111A0(pArg1, 82, nLocal1 + 1, nLocal2 - 1, 0, 1, nLocal3, 0, 0);
        Call_sub_00000001401111A0(pArg1, 82, nLocal1 - 1, nLocal2 + 1, 0, 1, nLocal3, 0, 0);
        Call_sub_00000001401111A0(pArg1, 82, nLocal1 - 1, nLocal2 - 1, 0, 1, nLocal3, 0, 0);
        return SOUNDINST_PlaySound(0x99A, pArg1, 0, 0, 0);
    }
}
