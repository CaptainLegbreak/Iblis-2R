#include <cstring>
#include "intrin.h"
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14006B290
{

struct UnitHashTable_140067470;
struct Unit;
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310

// The player in one of the eight places, or null when the place is empty.
// 0x000000014006B290
static __declspec(noinline) Unit* sub_000000014006B290(unsigned int nPlace)
{
    if (nPlace >= 8)
        return nullptr;
    const int nUnitId = g_0000000141C79000[nPlace];
    if (nUnitId == -1)
        return nullptr;
    return sub_0000000140067470(g_0000000141DCF310, nUnitId & 0x7F, nUnitId, 0);
}

template<class A0> __forceinline Unit* Call(A0&& a0)
{
    return sub_000000014006B290((unsigned int)a0);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x1408C4580) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.


struct D2AssertSite;
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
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
namespace dbg_143776B80 {
static __forceinline void* sub_0000000143776A30(void* a0, void* a1, void* a2) { return (void*)dbg_143776A30::bcStrCopy((void*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2); }

static __forceinline void* sub_0000000143776B80(void* pArg1, void* pArg2, void* pArg3)
{
    void* pLocal1 = (void*)strlen((const char*)pArg1);
    pArg2 = pArg2 > pLocal1 ? (void*)((long long)pArg2 - (long long)pLocal1) : nullptr;
    return (void*)((long long)pLocal1 + (long long)sub_0000000143776A30((void*)((long long)pArg1 + (long long)pLocal1), pArg2, pArg3));
}

}
namespace dbg_143777530 {
static __forceinline void* bcStrCopy(void* a0, void* a1, void* a2) { return (void*)dbg_143776A30::bcStrCopy((void*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2); }
static __forceinline void* bcStrCat(void* a0, void* a1, void* a2) { return (void*)dbg_143776B80::sub_0000000143776B80((void*)a0, (void*)a1, (void*)a2); }

static __forceinline void* sub_0000000143777530(void* dst, void* dstLen, void* value)
{
    if (!value)
        return bcStrCopy(dst, dstLen, (void*)"nullptr");
    bcStrCopy(dst, dstLen, (void*)"\"");
    bcStrCat(dst, dstLen, value);
    return bcStrCat(dst, dstLen, (void*)"\"");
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
namespace dbg_140892120 {
struct Object_14034D690;
struct Object_14034D690
{
    long long n00;                          // 0x00
    long long n08;                          // 0x08
    long long n10;                          // 0x10
};

static __forceinline void* sub_0000000143777530(void* a0, void* a1, void* a2) { return (void*)dbg_143777530::sub_0000000143777530((void*)a0, (void*)a1, (void*)a2); }
static __forceinline void sub_0000000143777CD0(void* a0) { dbg_143777CD0::sub_0000000143777CD0((dbg_143777CD0::Object_143777CD0*)a0); }
static __forceinline void sub_0000000143777E20(void* a0) { dbg_143777E20::sub_0000000143777E20((dbg_143777E20::Object_143777E20*)a0); }

static __forceinline void sub_0000000140892120(Object_14034D690* pArg1, void* pArg2)
{
    sub_0000000143777CD0(pArg1);
    sub_0000000143777530((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), pArg2);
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
namespace dbg_140891F80 {
struct Object_143777E80;
struct Object_14034D040;
struct Object_14034D040
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_0000000140892120(void* a0, void* a1) { dbg_140892120::sub_0000000140892120((dbg_140892120::Object_14034D690*)a0, (void*)a1); }
namespace bcDebugArgs {
static __forceinline void Truncate(Object_143777E80* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_0000000140891F80(Object_14034D040* pArg1, void* pArg2)
{
    if (pArg1->n08 > 0 && !(char)((unsigned char*)pArg1->p00)[0])
    {
        sub_0000000140892120(pArg1, pArg2);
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
namespace dbg_140891FF0 {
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
static __forceinline void* sub_0000000140891F80(void* a0, void* a1) { return (void*)dbg_140891F80::sub_0000000140891F80((dbg_140891F80::Object_14034D040*)a0, (void*)a1); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void D2_ReportAssertMessage(D2DetailedAssertSite* pArg1, void* pArg2)
{
    Object_140366150 tLocal1;
    Object_140366150_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_0000000140891F80(pLocal3, pArg2);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_1403A13D0 {
extern char g_0000000141DCF310[];   // 0x0000000141DCF310
// iblis: differs the debug build's source gives it this type

static __forceinline void* sub_00000001403A13D0(int nArg1)
{
    return (void*)((long long)g_0000000141DCF310 + (long long)nArg1 * 0x400);
}

}
namespace dbg_14039C750 {
static __forceinline void* sub_00000001403A13D0(int a0) { return (void*)dbg_1403A13D0::sub_00000001403A13D0(a0); }
void* sub_0000000140067470(void*, int, int, int);   // 0x0000000140067470
// iblis: differs the debug build's source gives it this prototype

static __forceinline void* sub_000000014039C750(int nArg1, int nArg2)
{
    int nLocal1 = nArg1 & 0x7F;
    void* pLocal2 = sub_00000001403A13D0(nArg2);
    void* pLocal3 = sub_0000000140067470(pLocal2, nLocal1, nArg1, nArg2);
    return pLocal3;
}

}
namespace dbg_14088DBF0 {
#define BC_ASSERT_MESSAGE(expr, message) ((void)0)
#define BC_ASSERT(...) ((void)0)
bool sub_0000000140891FF0(D2AssertSite*, const char*, ...);

struct Object_14088DBF0;
struct Object_14088DBF0
{
    char _unk0x00[0x5C4];
    int n5C4;                               // 0x5C4
    int n5C8;                               // 0x5C8
};

static __forceinline void* sub_000000014039C750(int a0, int a1) { return (void*)dbg_14039C750::sub_000000014039C750(a0, a1); }

static __forceinline void* sub_000000014088DBF0(Object_14088DBF0* pArg1)
{
    void* activeUnit = nullptr;
    if (pArg1->n5C4 != -1 || pArg1->n5C8 != 6)
    {
        activeUnit = sub_000000014039C750(pArg1->n5C4, pArg1->n5C8);
        BC_ASSERT_MESSAGE(activeUnit, "Active unit lookup failed. Seems the values to lookup the unit were not cleared but the unit was removed.");
    }
    return activeUnit;
}
#undef BC_ASSERT_MESSAGE
#undef BC_ASSERT
}
struct Object_14088DBF0;
struct UNIT;
struct Object_1408C4580;
struct Object_1408C4580
{
    char _unk0x00[0x5D8];
    int n5D8;                           // 0x5D8
};

static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
static __forceinline Unit* Ask_sub_000000014006B290(unsigned int a0) { return (Unit*)::Known_14006B290::Call(a0); }
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)Ask_sub_000000014006B290((unsigned int)a0); }
void sub_0000000140139CB0(void*, int, unsigned char, unsigned int, unsigned char);   // 0x0000000140139CB0
void sub_000000014013BB60(UNIT*, int, unsigned char);   // 0x000000014013BB60
static __forceinline void* sub_000000014088DBF0(Object_14088DBF0* a0) { return (void*)dbg_14088DBF0::sub_000000014088DBF0((dbg_14088DBF0::Object_14088DBF0*)a0); }

// 0x00000001401DA3F0
void sub_00000001401DA3F0(Object_1408C4580* pArg1, void* pArg2)
{
    void* pLocal2 = sub_000000014088DBF0((Object_14088DBF0*)pArg1);
    if (pLocal2 == Call_sub_000000014006B290(sub_0000000140367E00()))
    {
        sub_0000000140139CB0(0, pArg1->n5D8, 0, -1, 255);
        return;
    }
    sub_000000014013BB60((UNIT*)pLocal2, pArg1->n5D8, 0);
}
