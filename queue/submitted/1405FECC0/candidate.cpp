// The Debug build's source for this function (Iblis-2R-Debug 0x1415B5F80) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "intrin.h"
struct D2AssertSite;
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
namespace dbg_14040C780 {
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

static __forceinline void sub_000000014040C780(Object_14034D690* pArg1, void* pArg2)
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
namespace dbg_14040C570 {
struct Object_143777E80;
struct Object_14034D040;
struct Object_14034D040
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_000000014040C780(void* a0, void* a1) { dbg_14040C780::sub_000000014040C780((dbg_14040C780::Object_14034D690*)a0, (void*)a1); }
namespace bcDebugArgs {
static __forceinline void Truncate(Object_143777E80* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_000000014040C570(Object_14034D040* pArg1, void* pArg2)
{
    if (pArg1->n08 > 0 && !(char)((unsigned char*)pArg1->p00)[0])
    {
        sub_000000014040C780(pArg1, pArg2);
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
namespace dbg_14040C5E0 {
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
static __forceinline void* sub_000000014040C570(void* a0, void* a1) { return (void*)dbg_14040C570::sub_000000014040C570((dbg_14040C570::Object_14034D040*)a0, (void*)a1); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void D2_ReportAssertMessage(D2DetailedAssertSite* pArg1, void* pArg2)
{
    Object_140366150 tLocal1;
    Object_140366150_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_000000014040C570(pLocal3, pArg2);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_1415984B0 {
static __forceinline long long sub_00000001415984B0(char* pThis)
{
    return *(long long*)(pThis + 208);
}

}
namespace dbg_14158F8B0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT_TEXT_MESSAGE(expr, text, message) ((void)0)
#define BC_ASSERT(...) ((void)0)
bool sub_000000014040C5E0(D2AssertSite*, const char*, ...);

struct D2AssertSite;

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
static __forceinline void* sub_00000001415984B0(void* a0) { return (void*)(unsigned long long)dbg_1415984B0::sub_00000001415984B0((char*)a0); }

static __forceinline void* sub_000000014158F8B0()
{
    BC_ASSERT_TEXT_MESSAGE((*(void**)&g_0000000141E076A8), "s_panelManager", "Accessing global data before UI system has initialized.");
    return sub_00000001415984B0((*(void**)&g_0000000141E076A8));
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT_TEXT_MESSAGE
#undef BC_ASSERT
}
namespace dbg_1403A5E00 {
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

static __forceinline void sub_00000001403A5E00(Object_14034D690* pArg1, void* pArg2)
{
    sub_0000000143777CD0(pArg1);
    sub_0000000143777530((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), pArg2);
    sub_0000000143777E20(pArg1);
}

}
namespace dbg_1403A5B00 {
struct Object_143777E80;
struct Object_14034D040;
struct Object_14034D040
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_00000001403A5E00(void* a0, void* a1) { dbg_1403A5E00::sub_00000001403A5E00((dbg_1403A5E00::Object_14034D690*)a0, (void*)a1); }
namespace bcDebugArgs {
static __forceinline void Truncate(Object_143777E80* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_00000001403A5B00(Object_14034D040* pArg1, void* pArg2)
{
    if (pArg1->n08 > 0 && !(char)((unsigned char*)pArg1->p00)[0])
    {
        sub_00000001403A5E00(pArg1, pArg2);
        bcDebugArgs::Truncate((Object_143777E80*)pArg1);
    }
    return pArg1->p00;
}

}
namespace dbg_1403A5B70 {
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
static __forceinline void* sub_00000001403A5B00(void* a0, void* a1) { return (void*)dbg_1403A5B00::sub_00000001403A5B00((dbg_1403A5B00::Object_14034D040*)a0, (void*)a1); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void D2_ReportAssertMessage(D2DetailedAssertSite* pArg1, void* pArg2)
{
    Object_140366150 tLocal1;
    Object_140366150_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_00000001403A5B00(pLocal3, pArg2);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_1406A3D90 {
struct Object_1406A3D90;
struct Object_1406A3D90
{
    char _unk0x00[0x160];
    void* p160;                             // 0x160
};

static __forceinline void* sub_00000001406A3D90(Object_1406A3D90* pArg1)
{
    return pArg1->p160;
}

}
namespace dbg_140608C70 {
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

static __forceinline void sub_0000000140608C70(Object_14034D690* pArg1, void* pArg2)
{
    sub_0000000143777CD0(pArg1);
    sub_0000000143777530((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), pArg2);
    sub_0000000143777E20(pArg1);
}

}
namespace dbg_1406089A0 {
struct Object_143777E80;
struct Object_14034D040;
struct Object_14034D040
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_0000000140608C70(void* a0, void* a1) { dbg_140608C70::sub_0000000140608C70((dbg_140608C70::Object_14034D690*)a0, (void*)a1); }
namespace bcDebugArgs {
static __forceinline void Truncate(Object_143777E80* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_00000001406089A0(Object_14034D040* pArg1, void* pArg2)
{
    if (pArg1->n08 > 0 && !(char)((unsigned char*)pArg1->p00)[0])
    {
        sub_0000000140608C70(pArg1, pArg2);
        bcDebugArgs::Truncate((Object_143777E80*)pArg1);
    }
    return pArg1->p00;
}

}
namespace dbg_140608A10 {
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
static __forceinline void* sub_00000001406089A0(void* a0, void* a1) { return (void*)dbg_1406089A0::sub_00000001406089A0((dbg_1406089A0::Object_14034D040*)a0, (void*)a1); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void D2_ReportAssertMessage(D2DetailedAssertSite* pArg1, void* pArg2)
{
    Object_140366150 tLocal1;
    Object_140366150_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_00000001406089A0(pLocal3, pArg2);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_1415B5F10 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT_TEXT_MESSAGE(expr, text, message) ((void)0)
#define BC_ASSERT(...) ((void)0)
bool sub_0000000140608A10(D2AssertSite*, const char*, ...);

struct D2AssertSite;
struct Object_1415B6640;
struct Object_1415B5F10;
struct Object_1415B5F10
{
    char _unk0x00[0x160];
    void* p160;                         // 0x160
};

static __forceinline void sub_00000001415B5F10(Object_1415B5F10* pArg1, void* pArg2)
{
    BC_ASSERT_TEXT_MESSAGE((!pArg2 || sub_00000001415B6640((Object_1415B6640*)pArg2) == pArg1), "!widget || widget->GetParentPanel() == this", "Only children of the panel can be focused by it.");
    pArg1->p160 = pArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT_TEXT_MESSAGE
#undef BC_ASSERT
}
namespace dbg_1415CD9E0 {
#define BC_ASSERT_TEXT_MESSAGE(expr, text, message) ((void)0)
#define BC_VERIFIED(expr, text) ((bool)(expr))
#define BC_ASSERT(...) ((void)0)
bool sub_00000001403A5B70(D2AssertSite*, const char*, ...);

struct VerifySite
{
    const char* szFile;
    int nLine;
    const char* szMessage;
    const char* szTitle;
    const char* szExpression;
    unsigned char nKind;
};

struct Object_14038FF10;
struct Object_1406A3D90;
struct Object_1415B5E20;
struct Object_1415CD9E0;
struct Object_1415CD9E0
{
    char _unk0x00[0x180];
    unsigned char n180;                     // 0x180
    char _unk0x181[0x17];
    Object_14038FF10* p198;                 // 0x198
};

static __forceinline void* sub_00000001406A3D90(Object_1406A3D90* a0) { return (void*)dbg_1406A3D90::sub_00000001406A3D90((dbg_1406A3D90::Object_1406A3D90*)a0); }
struct Widget_1405FEBE0;
struct Screen_1405FEBE0;
Widget_1405FEBE0* sub_00000001405FEBE0(Screen_1405FEBE0*);   // 0x00000001405FEBE0
static __forceinline void* Call_sub_00000001405FEBE0(Object_1415B5E20* a0) { return (void*)sub_00000001405FEBE0((Screen_1405FEBE0*)a0); }
static __forceinline void sub_00000001415B5F10(void* a0, void* a1) { dbg_1415B5F10::sub_00000001415B5F10((dbg_1415B5F10::Object_1415B5F10*)a0, (void*)a1); }
struct SelectionGroup_1405EDCB0;
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(SelectionGroup_1405EDCB0*, SelectionWidget_1405EDCB0*, SelectionWidget_1405EDCB0*);   // 0x00000001405EDCB0
static __forceinline void Call_sub_00000001405EDCB0(void* a0, void* a1, void* a2) { sub_00000001405EDCB0((SelectionGroup_1405EDCB0*)a0, (SelectionWidget_1405EDCB0*)a1, (SelectionWidget_1405EDCB0*)a2); }

static __forceinline void sub_00000001415CD9E0(Object_1415CD9E0* pArg1, Object_14038FF10* panel)
{
    if (BC_VERIFIED(panel, "panel"))
    {
        BC_ASSERT_TEXT_MESSAGE(sub_000000014038FF10(panel), "panel->GetVisible()", "An invisible panel should not receive focus.");
        void* pLocal1 = sub_00000001406A3D90((Object_1406A3D90*)panel) ? sub_00000001406A3D90((Object_1406A3D90*)panel) : Call_sub_00000001405FEBE0((Object_1415B5E20*)panel);
        sub_00000001415B5F10(panel, pLocal1);
        void* pLocal2 = &pArg1->n180;
        Call_sub_00000001405EDCB0(pLocal2, panel, pLocal1);
        pArg1->p198 = panel;
    }
}
#undef BC_ASSERT_TEXT_MESSAGE
#undef BC_VERIFIED
#undef BC_ASSERT
}
struct D2UIManagerStrc;
struct D2UIWidgetStrc;

static __forceinline D2UIManagerStrc* sub_000000014158F8B0() { return (D2UIManagerStrc*)dbg_14158F8B0::sub_000000014158F8B0(); }
static __forceinline void sub_00000001415CD9E0(D2UIManagerStrc* a0, D2UIWidgetStrc* a1) { dbg_1415CD9E0::sub_00000001415CD9E0((dbg_1415CD9E0::Object_1415CD9E0*)a0, (dbg_1415CD9E0::Object_14038FF10*)a1); }

// 0x00000001405FECC0
void sub_00000001405FECC0(D2UIWidgetStrc* pWidget)
{
    D2UIManagerStrc* pManager = sub_000000014158F8B0();
    sub_00000001415CD9E0(pManager, pWidget);
}
