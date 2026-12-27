// The Debug build's source for this function (Iblis-2R-Debug 0x1409EE020) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <assert.h>
#include "intrin.h"
#include "stdarg.h"
#include "D2Assert.h"
struct D2AssertSite;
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
    BC_ASSERT(hUnit);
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
    BC_ASSERT(hUnit);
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
namespace dbg_14041DF40 {
static __forceinline int sub_000000014041DF40(int nArg1)
{
    return nArg1 >= 0 ? nArg1 : -nArg1;
}

}
namespace dbg_140335480 {
struct Object_140335480;
struct Object_140335480
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
};

static __forceinline void* sub_0000000140335480(Object_140335480* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    pArg1->p00 = pArg2;
    pArg1->p08 = pArg3;
    pArg1->p10 = 0;
    pArg1->p18 = pArg4;
    if (pArg1->p08 > (void*)0)
    {
        ((unsigned char*)pArg1->p00)[0] = 0;
    }
    return pArg1;
}

}
namespace dbg_143776A30 {
struct Object_143776A30;
struct Object_143776A30
{
    unsigned char n00;                  // 0x00
};

extern "C" void* memcpy(void*, const void*, unsigned long long);
extern "C" unsigned long long strlen(const char*);

static __forceinline void* bcStrCopy(void* pArg1, unsigned long long nArg2, void* pArg3)
{
    void* pLocal1 = (void*)strlen((const char*)pArg3);
    if (nArg2 > 0)
    {
        --nArg2;
        unsigned long long nLocal2 = pLocal1 < (void*)nArg2 ? (unsigned long long)pLocal1 : nArg2;
        memcpy(pArg1, pArg3, nLocal2);
        ((Object_143776A30*)((char*)pArg1 + nLocal2))->n00 = 0;
    }
    return pLocal1;
}

}
namespace dbg_14054BAC0 {
static __forceinline void* sub_0000000143776A30(void* a0, void* a1, void* a2) { return (void*)dbg_143776A30::bcStrCopy((void*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2); }

static __forceinline void sub_000000014054BAC0(void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000143776A30(pArg1, pArg2, !pArg3 ? (void*)"{null}" : pArg3);
}

}
namespace dbg_140547910 {
static __forceinline void sub_000000014054BAC0(void* a0, void* a1, void* a2) { dbg_14054BAC0::sub_000000014054BAC0((void*)a0, (void*)a1, (void*)a2); }

static __forceinline void sub_0000000140547910(void* p0, void* p1, void** p2)
{
    sub_000000014054BAC0(p0, p1, *p2);
}

}
namespace dbg_14377EC80 {
struct Object_14377EC80;
struct Object_14377EC80
{
    long long n00;                          // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
};

static __forceinline void* bcStrCopy(void* a0, void* a1, void* a2) { return (void*)dbg_143776A30::bcStrCopy((void*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2); }

namespace bcDebugArgs { void Append(Object_14377EC80* pArg1, void* str); }

static __forceinline void bcDebugArgs::Append(Object_14377EC80* pArg1, void* str)
{
    if (pArg1->n10 < pArg1->n08)
    {
        long long nLocal1 = (long long)bcStrCopy((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), str);
        unsigned long long nLocal2 = pArg1->n10;
        pArg1->n10 = nLocal2 + nLocal1;
        if (pArg1->n10 >= pArg1->n08)
            pArg1->n10 = pArg1->n08 - 1;
    }
}

}
namespace dbg_143777CD0 {
struct Object_14377EC80;
struct Object_143777CD0;
struct Object_143777CD0
{
    void* m_dst;                            // 0x00
    char _unk0x08[0x10];
    void* m_names;                          // 0x18
};

namespace bcDebugArgs {
static __forceinline void Append(Object_14377EC80* a0, void* a1) { dbg_14377EC80::bcDebugArgs::Append((dbg_14377EC80::Object_14377EC80*)a0, (void*)a1); }
}
extern "C" unsigned long long strlen(const char*);

static __forceinline void sub_0000000143777CD0(Object_143777CD0* pArg1)
{
    if ((char)((unsigned char*)pArg1->m_dst)[0])
    {
        bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)"\n");
    }
    if (pArg1->m_names)
    {
        unsigned long long name = (unsigned long long)pArg1->m_names;
        if (!(char)((unsigned char*)((void*)name))[0])
        {
            ++name;
            if (!(char)((unsigned char*)((void*)name))[0])
            {
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)"... = ");
            }
            else
            {
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)"[");
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)name);
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)"] = ...\n... = ");
            }
        }
        else
        {
            if ((char)((unsigned char*)((void*)name))[0] != 34)
            {
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)name);
                bcDebugArgs::Append((Object_14377EC80*)pArg1, (void*)" = ");
            }
        }
        if ((char)((unsigned char*)((void*)name))[0])
        {
            pArg1->m_names = (char*)(void*)name + strlen((const char*)name) + 1;
        }
    }
}

}
namespace dbg_143777E20 {
struct Object_143777E20;
struct Object_143777E20
{
    void* p00;                          // 0x00
    char _unk0x08[0x8];
    unsigned long long n10;             // 0x10
};

extern "C" unsigned long long strlen(const char*);

static __forceinline void sub_0000000143777E20(Object_143777E20* pArg1)
{
    unsigned long long nLocal1 = strlen((const char*)((char*)pArg1->p00 + pArg1->n10));
    void* pLocal2 = (void*)pArg1->n10;
    pArg1->n10 = (unsigned long long)((char*)pLocal2 + nLocal1);
}

}
namespace dbg_140546890 {
struct Object_14034D690;
struct Object_14034D690
{
    long long n00;                          // 0x00
    long long n08;                          // 0x08
    long long n10;                          // 0x10
};

static __forceinline void* sub_0000000140547910(void* a0, void* a1, void* a2) { dbg_140547910::sub_0000000140547910((void*)a0, (void*)a1, (void**)a2); return (void*)0; }
static __forceinline void sub_0000000143777CD0(void* a0) { dbg_143777CD0::sub_0000000143777CD0((dbg_143777CD0::Object_143777CD0*)a0); }
static __forceinline void sub_0000000143777E20(void* a0) { dbg_143777E20::sub_0000000143777E20((dbg_143777E20::Object_143777E20*)a0); }

static __forceinline void sub_0000000140546890(Object_14034D690* pArg1, void* pArg2)
{
    sub_0000000143777CD0(pArg1);
    sub_0000000140547910((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), pArg2);
    sub_0000000143777E20(pArg1);
}

}
namespace dbg_1436FF570 {
static __forceinline void* sub_00000001436FF570(char cArg1)
{
    return (void*)(long long)(!(cArg1 & 0x80) ? 1 : (cArg1 & 0xE0) == 192 && (unsigned char)cArg1 >= 194 ? 2 : (cArg1 & 0xF0) == 224 ? 3 : (cArg1 & 0xF8) == 240 && (unsigned char)cArg1 < 245 ? 4 : 0);
}

}
namespace dbg_14377FE40 {
static __forceinline bool sub_000000014377FE40(char cArg1)
{
    return (cArg1 & 0xC0) == 128;
}

}
namespace dbg_143778B00 {
static __forceinline void* sub_00000001436FF570(char a0) { return (void*)dbg_1436FF570::sub_00000001436FF570(a0); }
static __forceinline bool sub_000000014377FE40(char a0) { return dbg_14377FE40::sub_000000014377FE40(a0); }

static __forceinline void* _bcUtf8TrailingPartialSequenceLen(unsigned char* dst, unsigned char* dstEnd)
{
    unsigned char* truncateEnd = dstEnd;
    while (truncateEnd > dst && sub_000000014377FE40(truncateEnd[-1]))
    {
        --truncateEnd;
    }
    if (truncateEnd > dst)
    {
        long long sequenceLength = (long long)sub_00000001436FF570(truncateEnd[-1]);
        if ((unsigned long long)sequenceLength > 1)
        {
            --truncateEnd;
            if ((unsigned long long)((long long)truncateEnd + sequenceLength) > (unsigned long long)dstEnd)
                return (void*)((long long)dstEnd - (long long)truncateEnd);
        }
    }
    return nullptr;
}

}
namespace dbg_143777E80 {
struct Object_143777E80;
struct Object_143777E80_1;
struct Object_143777E80_1
{
    char _unk0x00[0x3];
};
struct Object_143777E80
{
    long long n00;                          // 0x00
    unsigned long long n08;                 // 0x08
    Object_143777E80_1* p10;                // 0x10
};

static __forceinline void* bcStrCopy(void* a0, void* a1, void* a2) { return (void*)dbg_143776A30::bcStrCopy((void*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2); }
static __forceinline void* _bcUtf8TrailingPartialSequenceLen(unsigned char* a0, unsigned char* a1) { return (void*)dbg_143778B00::_bcUtf8TrailingPartialSequenceLen((unsigned char*)a0, (unsigned char*)a1); }

namespace bcDebugArgs { void Truncate(Object_143777E80* pArg1); }

static __forceinline void bcDebugArgs::Truncate(Object_143777E80* pArg1)
{
    if (pArg1->n08 > 3 && (unsigned long long)pArg1->p10 == pArg1->n08 - 1)
    {
        --pArg1->p10;
        long long nLocal1 = (long long)_bcUtf8TrailingPartialSequenceLen((unsigned char*)pArg1->n00, (unsigned char*)(pArg1->n00 + (long long)pArg1->p10));
        Object_143777E80_1* pLocal2 = pArg1->p10;
        pArg1->p10 = (Object_143777E80_1*)((long long)pLocal2 - nLocal1);
        bcStrCopy((void*)(pArg1->n00 + (long long)pArg1->p10), (void*)(pArg1->n08 - (long long)pArg1->p10), (void*)"...");
        ++pArg1->p10;
    }
}

}
namespace dbg_1405466F0 {
struct Object_143777E80;
struct Object_14034D040;
struct Object_14034D040
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_0000000140546890(void* a0, void* a1) { dbg_140546890::sub_0000000140546890((dbg_140546890::Object_14034D690*)a0, (void*)a1); }
namespace bcDebugArgs {
static __forceinline void Truncate(Object_143777E80* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_00000001405466F0(Object_14034D040* pArg1, void* pArg2)
{
    if (pArg1->n08 > 0 && !(char)((unsigned char*)pArg1->p00)[0])
    {
        sub_0000000140546890(pArg1, pArg2);
        bcDebugArgs::Truncate((Object_143777E80*)pArg1);
    }
    return pArg1->p00;
}

}
namespace dbg_141A0DEF0 {
static __forceinline void bcAtomicThreadFence(int m)
{
    if (!m)
    {
        return;
    }
    if (m != 5)
    {
        return;
    }
    ;
}

}
namespace dbg_143780BC0 {
extern void* g_0000000149AEE740;
static __forceinline void bcAtomicThreadFence(int a0) { dbg_141A0DEF0::bcAtomicThreadFence(a0); }

static __forceinline bool _bcCallHandleError(void* record, void* detail)
{
    void* handler = g_0000000149AEE740;
    bcAtomicThreadFence(2);
    void* pLocal2 = handler;
    return ((bool (*)(void*, void*))pLocal2)(record, detail);
}

}
namespace dbg_140546760 {
struct D2AssertArgsStrc;
struct D2DetailedAssertSite;
struct Object_140366150;
struct Object_140366150_1;
struct Object_140366150_1
{
    char _unk0x00[0x20];
};
struct Object_140366150
{
    char _unk0x00[0x1000];
};
struct D2DetailedAssertSite
{
    char _unk0x00[0x10];
    void* p10;                              // 0x10
};

static __forceinline void* sub_0000000140335480(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_140335480::sub_0000000140335480((dbg_140335480::Object_140335480*)a0, (void*)a1, (void*)a2, (void*)a3); }
static __forceinline void* sub_00000001405466F0(void* a0, void* a1) { return (void*)dbg_1405466F0::sub_00000001405466F0((dbg_1405466F0::Object_14034D040*)a0, (void*)a1); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void D2_ReportAssertMessage(D2DetailedAssertSite* pArg1, void* pArg2)
{
    Object_140366150 tLocal1;
    Object_140366150_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_00000001405466F0(pLocal3, pArg2);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_142B13330 {
extern void* g_00000001479134E8[];

static __forceinline void** sub_0000000142B13330(void** pThis)
{
    *pThis = g_00000001479134E8;
    return pThis;
}

}
namespace dbg_143768950 {
struct Object_143768950;
struct Object_143768950
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

extern char g_000000014826C988[];
static __forceinline void* sub_0000000142B13330(void* a0) { return (void*)dbg_142B13330::sub_0000000142B13330((void**)a0); }

static __forceinline void* sub_0000000143768950(Object_143768950* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000142B13330(pArg1);
    pArg1->p00 = g_000000014826C988;
    pArg1->p08 = pArg2;
    pArg1->p10 = pArg2;
    pArg1->p18 = pArg3;
    pArg1->p20 = nullptr;
    return pArg1;
}

}
namespace dbg_14376BCF0 {
struct Object_14376BCF0;
struct Object_14376BCF0_1;
struct Object_14376BCF0
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
    Object_14376BCF0_1* p10;            // 0x10
    unsigned long long n18;             // 0x18
    unsigned long long n20;             // 0x20
};
struct Object_14376BCF0_1
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_000000014376BCF0(Object_14376BCF0* pArg1)
{
    if (pArg1->n18)
    {
        if (pArg1->n20 >= pArg1->n18)
        {
            pArg1->p10 = (Object_14376BCF0_1*)((char*)pArg1->p08 + pArg1->n18 + -1);
        }
        pArg1->p10->n00 = 0;
    }
    return *(int*)((char*)pArg1 + 32);
}

}
namespace dbg_143782AF0 {
#define BC_ASSERT(...) ((void)0)
struct Object_143749D00;
struct Object_143749D00
{
    void* _unk0x00[5];
};

void sub_000000014375A630(void*, void*, unsigned char, void*);
static __forceinline void* sub_0000000143768950(void* a0, void* a1, void* a2) { return (void*)dbg_143768950::sub_0000000143768950((dbg_143768950::Object_143768950*)a0, (void*)a1, (void*)a2); }
static __forceinline int sub_000000014376BCF0(void* a0) { return dbg_14376BCF0::sub_000000014376BCF0((dbg_14376BCF0::Object_14376BCF0*)a0); }

static __forceinline int sub_0000000143782AF0(void* pArg1, void* pArg2, void* format, void* pArg4)
{
    BC_ASSERT(format);
    if (!format || !pArg1 && pArg2 > nullptr)
        return -1;
    Object_143749D00 tLocal1;
    sub_0000000143768950(&tLocal1, pArg1, pArg2);
    sub_000000014375A630(format, pArg4, 0, &tLocal1);
    return sub_000000014376BCF0(&tLocal1);
}
#undef BC_ASSERT
}
namespace dbg_140547950 {
static __forceinline int bcVSNPrintf(void* a0, void* a1, void* a2, void* a3) { return dbg_143782AF0::sub_0000000143782AF0((void*)a0, (void*)a1, (void*)a2, (void*)a3); }

static __forceinline void* sub_0000000140547950(void* pArg1, void* pArg2, ...)
{
    char* pLocal1;
    va_start(pLocal1, pArg2);
    bcVSNPrintf(pArg1, (void*)256, pArg2, pLocal1);
    pLocal1 = 0;
    return pArg1;
}

}
namespace dbg_14090DEA0 {
struct Object_14090DEA0;
struct ROOM;
struct Object_14090DEA0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};
struct ROOM
{
    char _unk0x00[0x80];
    unsigned char n80;                      // 0x80
};

static __forceinline int sub_000000014090DEA0(ROOM* pArg1, int nArg2, int nArg3)
{
    if (!pArg1)
        return 0;
    Object_14090DEA0* pLocal1 = (Object_14090DEA0*)(&pArg1->n80);
    return nArg2 >= pLocal1->n00 && nArg2 < pLocal1->n00 + pLocal1->n08 && nArg3 >= pLocal1->n04 && nArg3 < pLocal1->n04 + pLocal1->n0C ? 1 : 0;
}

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
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
}
#define BC_ASSERT_WITH(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT_VALUE_WITH(expr, text, message, report, ...) (true)
#define BC_ASSERT(...) ((void)0)
struct D2AssertSite;
struct Object_140A65CD0_1;
struct ROOM;
struct UNIT;
struct Object_1409EE020;
struct Object_1409EE020_1;
struct Object_1409EE020_2;
struct D2Coord
{
    unsigned short wX;                  // 0x00
    unsigned short wY;                  // 0x02
};
struct Object_1409EE020
{
    unsigned int n00;                   // 0x00
    unsigned int n04;                   // 0x04
    char _unk0x08[0x8];
    unsigned short n10;                 // 0x10
    unsigned short n12;                 // 0x12
    char _unk0x14[0xC];
    void* p20;                          // 0x20
    char _unk0x28[0x8];
    int n30;                            // 0x30
    int n34;                            // 0x34
    char _unk0x38[0x10];
    int n48;                            // 0x48
    int n4C;                            // 0x4C
    char _unk0x50[0x20];
    void* p70;                          // 0x70
    char _unk0x78[0x50];
    int aC8[1];
};
struct Object_1409EE020_1
{
    long long _unk0x00[32];
};
struct Object_1409EE020_2
{
    int _unk0x00[1];
};

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline int sub_000000014041DF40(int a0) { return dbg_14041DF40::sub_000000014041DF40(a0); }
static __forceinline bool sub_0000000140546760(D2AssertSite* a0, void* const& a1) { dbg_140546760::D2_ReportAssertMessage((dbg_140546760::D2DetailedAssertSite*)a0, (void*)&a1); return (bool)0; }
void* sub_0000000140547950(void*, void*, ...);
static __forceinline int sub_000000014090DEA0(ROOM* a0, int a1, int a2) { return dbg_14090DEA0::sub_000000014090DEA0((dbg_14090DEA0::ROOM*)a0, a1, a2); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct Path;
int sub_0000000140244E60(Path*, int, int);   // 0x0000000140244E60
static __forceinline int Call_sub_0000000140244E60(Object_140A65CD0_1* a0, int a1, int a2) { return (int)sub_0000000140244E60((Path*)a0, a1, a2); }

// 0x0000000140223500
int PATH_ComputePathClassicMissile(Object_1409EE020* pArg1, void* pArg2)
{
    D2Coord tStart;
    tStart.wX = (unsigned short)(pArg1->n00 >> 16);
    tStart.wY = (unsigned short)(pArg1->n04 >> 16);
    pArg1->n30 = 0;
    if (pArg1->p70)
    {
        pArg1->n10 = (unsigned short)UnitGetGameX((UNIT*)pArg1->p70);
        pArg1->n12 = (unsigned short)UnitGetGameY((UNIT*)pArg1->p70);
    }
    Object_1409EE020_1 tLocal3;
    BC_ASSERT_WITH(sub_000000014041DF40(tStart.wX - pArg1->n10) < 100, "ABS(tStart.wX - ptPath->tTargetCoord.wX) < PATH_MAX_MISSILE_RANGE", "csprintf(szTemporary, \"Missile Firing too far : %d\", UnitGetClassEx(hUnit, \"D:\\\\jenkins\\\\workspace\\\\diablo2_pipeline\\\\Source\\\\D2Common\\\\src\\\\Path\\\\Path.cpp\", 533u))", sub_0000000140546760, sub_0000000140547950(&tLocal3, (void*)"Missile Firing too far : %d", UnitGetClassEx((UNIT*)pArg2, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Path\\Path.cpp", 533)));
    BC_ASSERT_WITH(sub_000000014041DF40(tStart.wY - pArg1->n12) < 100, "ABS(tStart.wY - ptPath->tTargetCoord.wY) < PATH_MAX_MISSILE_RANGE", "csprintf(szTemporary, \"Missile Firing too far : %d\", UnitGetClassEx(hUnit, \"D:\\\\jenkins\\\\workspace\\\\diablo2_pipeline\\\\Source\\\\D2Common\\\\src\\\\Path\\\\Path.cpp\", 534u))", sub_0000000140546760, sub_0000000140547950(&tLocal3, (void*)"Missile Firing too far : %d", UnitGetClassEx((UNIT*)pArg2, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Path\\Path.cpp", 534)));
    if (sub_000000014041DF40(tStart.wX - pArg1->n10) >= 100 || sub_000000014041DF40(tStart.wY - pArg1->n12) >= 100)
    {
        return 0;
    }
    if (!pArg1->n10 || !pArg1->n12)
    {
        return 0;
    }
    pArg1->n34 = 1;
    *(Object_1409EE020_2*)&pArg1->aC8[0] = *(Object_1409EE020_2*)&*(int*)((char*)pArg1 + 16);
    pArg1->n4C = 0;
    Call_sub_0000000140244E60((Object_140A65CD0_1*)pArg1, 1, 1);
    if (!sub_000000014090DEA0((ROOM*)pArg1->p20, pArg1->n10, pArg1->n12))
    {
        pArg1->n48 |= 1;
    }
    return pArg1->n34;
}
