// The Debug build's source for this function (Iblis-2R-Debug 0x1406946D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include "D2Assert.h"
namespace dbg_140388900 {
#define BC_ASSERT(...) ((void)0)
struct sub_0000000140388900_Object;

struct sub_0000000140388900_UniquePtr
{
    sub_0000000140388900_Object* m_pointer;                   // +0x00

    sub_0000000140388900_Object* operator->() const;
};

__forceinline sub_0000000140388900_Object* sub_0000000140388900_UniquePtr::operator->() const
{
    BC_ASSERT(m_pointer);
    return m_pointer;
}
#undef BC_ASSERT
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
    __forceinline void* operator->() { return (void*)((dbg_140388900::sub_0000000140388900_UniquePtr*)this)->operator->(); }
    void* _unk0x00[1];
};
struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

static __forceinline int sub_000000014036B240()
{
    Object_14036B240* pSettings = (Object_14036B240*)g_0000000141D22448;
    const int nId = pSettings->n68 == 0x7FFFFFFE ? 1 : pSettings->n68 + 1;
    pSettings->n68 = nId;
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
namespace dbg_140369570 {
extern int g_0000000149D2BB1C;

static __forceinline int sub_0000000140369570()
{
    return g_0000000149D2BB1C;
}

}
namespace dbg_140369CC0 {
static __forceinline int sub_0000000140369570() { return dbg_140369570::sub_0000000140369570(); }

static __forceinline unsigned char sub_0000000140369CC0()
{
    unsigned char nLocal1;
    switch (sub_0000000140369570())
    {
    case 5:
    case 6:
    {
        nLocal1 = 1;
        break;
    }
    case 7:
    case 8:
    {
        nLocal1 = 2;
        break;
    }
    case 0:
    {
        nLocal1 = 3;
        break;
    }
    default:
    {
        nLocal1 = 0;
    }
    }
    return (unsigned char)nLocal1;
}

}
namespace dbg_14036AEC0 {
extern bool g_0000000141C79044;   // 0x0000000141C79044
// iblis: differs the parameters the caller really passes, and types of this unit

static __forceinline int sub_000000014036AEC0()
{
    return g_0000000141C79044;
}

}
namespace dbg_14036B020 {
struct D2TerrorZoneTableStrc
{
    char _unk0x00[0x5C];
    unsigned char b5C;                                         // +0x5C
};

template <typename T>
struct TerrorZoneUniquePtr
{
    T* m_pointer;

    __forceinline T* operator->() const { return (T*)((dbg_140388900::sub_0000000140388900_UniquePtr*)this)->operator->(); }
};

struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

static __forceinline unsigned char sub_000000014036B020()
{
    return (*(TerrorZoneUniquePtr<D2TerrorZoneTableStrc>*)&g_0000000141D22448)->b5C;
}

}
namespace dbg_14036B170 {
struct Object_14036B170;
struct Object_14036B170
{
    char _unk0x00[0x60];
    int n60;                            // 0x60
};

struct sub_0000000140388900_UniquePtr
{
    __forceinline void* operator->() { return (void*)((dbg_140388900::sub_0000000140388900_UniquePtr*)this)->operator->(); }
    void* _unk0x00[1];
};
extern int g_0000000149D2BB1C;
struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

static __forceinline int sub_000000014036B170()
{
    switch (g_0000000149D2BB1C)
    {
    case 1:
    case 2:
        return ((Object_14036B170*)((sub_0000000140388900_UniquePtr*)((char*)&g_0000000141D22448))->operator->())->n60;
    default:
        return 1;
    }
}

}
namespace dbg_140385C00 {
struct Object_140385C00;
struct Object_140385C00
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    char _unk0x02[0x2];
    int n04;                                // 0x04
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_0000000140385C00(Object_140385C00* pArg1)
{
    pArg1->n00 = 0;
    pArg1->n01 = 0;
    pArg1->n04 = 0;
    pArg1->n08 = 0;
    return pArg1;
}

}
namespace dbg_14036AED0 {
struct Object_140385C00;
struct Object_14036AED0;
struct Object_14036AED0_1;
struct Object_14036AED0
{
    Object_14036AED0() = default; Object_14036AED0(int);
    unsigned char n00;                  // 0x00
    unsigned char n01;                  // 0x01
    unsigned short _unk0x02;
    int n04;                            // 0x04
    unsigned char n08;                  // 0x08
    unsigned char _unk0x09;
    unsigned short _unk0x0A;
};
struct Object_14036AED0_1
{
    int _unk0x00[3];
};

static __forceinline unsigned char sub_0000000140369CC0() { return (unsigned char)dbg_140369CC0::sub_0000000140369CC0(); }
static __forceinline int sub_000000014036AEC0() { return (int)dbg_14036AEC0::sub_000000014036AEC0(); }
static __forceinline unsigned char sub_000000014036B020() { return (unsigned char)dbg_14036B020::sub_000000014036B020(); }
static __forceinline int sub_000000014036B170() { return dbg_14036B170::sub_000000014036B170(); }
static __forceinline void* sub_0000000140385C00(Object_140385C00* a0) { return (void*)dbg_140385C00::sub_0000000140385C00((dbg_140385C00::Object_140385C00*)a0); }

static __forceinline void* sub_000000014036AED0(void* pArg1)
{
    Object_14036AED0 tLocal1;
    sub_0000000140385C00((Object_140385C00*)(&tLocal1));
    tLocal1.n00 = (unsigned char)sub_000000014036AEC0();
    tLocal1.n08 = (unsigned char)sub_0000000140369CC0();
    tLocal1.n01 = sub_000000014036B020();
    tLocal1.n04 = sub_000000014036B170();
    *(Object_14036AED0_1*)pArg1 = *(Object_14036AED0_1*)(&tLocal1);
    return pArg1;
}

}
namespace dbg_1403A6290 {
static __forceinline void sub_00000001403A6290(void* pArg1)
{
}

}
namespace dbg_14039B4A0 {
struct Object_14039B4A0;
struct Object_14039B4A0_1;
#pragma pack(push, 1)
struct Object_14039B4A0_1
{
    void* _unk0x00[1];
    int _unk0x08;
};
#pragma pack(pop)
struct Object_14039B4A0
{
    void* _unk0x00[2];
};

static __forceinline void* sub_000000014036AED0(void* a0) { return (void*)dbg_14036AED0::sub_000000014036AED0((void*)a0); }
static __forceinline void sub_00000001403A6290(void* a0) { dbg_1403A6290::sub_00000001403A6290((void*)a0); }

static __forceinline void* sub_000000014039B4A0(Object_14039B4A0_1* pArg1, void* pArg2)
{
    Object_14039B4A0 tLocal1;
    Object_14039B4A0_1 tLocal2;
    tLocal2 = *(Object_14039B4A0_1*)sub_000000014036AED0(&tLocal1);
    if (0)
        sub_00000001403A6290(&pArg2);
    *pArg1 = tLocal2;
    return pArg1;
}

}
namespace dbg_1409F3830 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x1BD];
    unsigned char nDataSet;                  // +0x1BD
};

static __forceinline unsigned char UnitGetGameVersion(const UNIT* hUnit)
{
    if (!hUnit)
        return 0;
    return hUnit->nDataSet;
}
#undef BC_ASSERT
}
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("UnitGetClass() called with nullptr Unit from FILE:%s  LINE:%d\n", szFile, nLine);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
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
struct Object_14039B4A0_1;
struct UNIT;
struct Object_1406946D0;
struct Object_1406946D0_1;
struct Object_1406946D0_2;
struct Object_1406946D0
{
    int _unk0x00[3];
};
struct Object_1406946D0_1
{
    unsigned char n00;                  // 0x00
    unsigned char _unk0x01;
    unsigned short _unk0x02;
    int _unk0x04;
    void* _unk0x08[1];
    unsigned char n10;                  // 0x10
};
struct Object_1406946D0_2
{
    char _unk0x00[0x90];
    unsigned short a90[1];
};

static __forceinline int sub_000000014036B240() { return dbg_14036B240::sub_000000014036B240(); }
static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline void* sub_000000014039B4A0(Object_14039B4A0_1* a0, void* a1) { return (void*)dbg_14039B4A0::sub_000000014039B4A0((dbg_14039B4A0::Object_14039B4A0_1*)a0, (void*)a1); }
struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char, int);   // 0x00000001400670E0
static __forceinline void* Call_sub_00000001400670E0(unsigned char a0, int a1) { return (void*)sub_00000001400670E0((unsigned char)a0, a1); }
struct D2UnitStrc;
D2UnitStrc* sub_0000000140111270(D2UnitStrc*, int, int, int, int, int, int, int, int);   // 0x0000000140111270
static __forceinline void* Call_sub_0000000140111270(UNIT* a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8) { return (void*)sub_0000000140111270((D2UnitStrc*)a0, a1, a2, a3, a4, a5, a6, a7, a8); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline unsigned int UnitGetMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }
static __forceinline bool sub_00000001409FB8D0(void* a0, int a1) { return dbg_1409FB8D0::sub_00000001409FB8D0((void*)a0, a1); }

// 0x000000014016D000
void NPCMENU_StateMonOverlay(void* pArg1, int nArg2, int nArg3)
{
    unsigned char nLocal1 = UnitGetGameVersion((UNIT const*)pArg1);
    Object_1406946D0_2* pLocal2 = (Object_1406946D0_2*)Call_sub_00000001400670E0(nLocal1, (short)UnitGetClassEx((UNIT*)pArg1, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\MonUnique.cpp", 808));
    Object_1406946D0_1 tLocal3;
    *(Object_1406946D0*)(&tLocal3) = *(Object_1406946D0*)sub_000000014039B4A0((Object_14039B4A0_1*)(&tLocal3.n10), pArg1);
    unsigned char nLocal4 = tLocal3.n00;
    int nLocal5 = (short)pLocal2->a90[(unsigned int)nLocal4];
    if (!UnitGetMode((UNIT const*)pArg1) && sub_00000001409FB8D0(pArg1, 4))
    {
        int nLocal6 = sub_000000014036B240();
        if (nLocal5 == 1)
        {
            int nLocal7 = UnitGetGameY((UNIT*)pArg1);
            int nLocal8 = UnitGetGameX((UNIT*)pArg1);
            Call_sub_0000000140111270((UNIT*)pArg1, 427, nLocal8, nLocal7, 0, 1, nLocal6, 0, 0);
        }
        else
        {
            if (nLocal5 >= 2)
            {
                int nLocal9 = UnitGetGameY((UNIT*)pArg1);
                int nLocal10 = UnitGetGameX((UNIT*)pArg1);
                Call_sub_0000000140111270((UNIT*)pArg1, 428, nLocal10, nLocal9, 0, 1, nLocal6, 0, 0);
            }
        }
        int nLocal11 = UnitGetGameY((UNIT*)pArg1);
        int nLocal12 = UnitGetGameX((UNIT*)pArg1);
        Call_sub_0000000140111270((UNIT*)pArg1, 426, nLocal12, nLocal11, 0, 1, nLocal6, 0, 0);
    }
}
