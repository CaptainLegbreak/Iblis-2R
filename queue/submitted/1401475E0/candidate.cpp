// The Debug build's source for this function (Iblis-2R-Debug 0x1404BAA00) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
#include "intrin.h"
#include <intrin.h>
#include <new>
struct Rel_Place {};
__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }
__forceinline void operator delete(void*, Rel_Place, void*) {}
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
namespace dbg_1435EC9D0 {
static __forceinline bool bcIsPrint(unsigned int c)
{
    return c >= 32 && c <= 126;
}

}
namespace dbg_143779720 {
static __forceinline bool bcIsPrint(unsigned int a0) { return dbg_1435EC9D0::bcIsPrint((unsigned int)a0); }
static __forceinline void* sub_0000000143776B80(void* a0, void* a1, void* a2) { return (void*)dbg_143776B80::sub_0000000143776B80((void*)a0, (void*)a1, (void*)a2); }

static __forceinline int sub_0000000143779720(void* dst, void* dstLen, unsigned long long value)
{
    unsigned long long length = 0;
    unsigned char skipLeadingZeroes = 1;
    unsigned long long i = 8;
    void* pLocal4;
    unsigned char digits[9];
    while ((pLocal4 = (void*)i, --i, pLocal4))
    {
        char c = (char)(value >> (i << 3));
        if (!c && skipLeadingZeroes)
        {
            continue;
        }
        skipLeadingZeroes = 0;
        if (!bcIsPrint(c))
        {
            return 0;
        }
        digits[length] = (unsigned char)c;
        ++length;
    }
    if (!length)
    {
        return 0;
    }
    digits[length] = 0;
    sub_0000000143776B80(dst, dstLen, (void*)", '");
    sub_0000000143776B80(dst, dstLen, digits);
    return (int)(long long)sub_0000000143776B80(dst, dstLen, (void*)"'");
}

}
namespace dbg_14054BAC0 {
static __forceinline void* sub_0000000143776A30(void* a0, void* a1, void* a2) { return (void*)dbg_143776A30::bcStrCopy((void*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2); }

static __forceinline void sub_000000014054BAC0(void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000143776A30(pArg1, pArg2, !pArg3 ? (void*)"{null}" : pArg3);
}

}
namespace dbg_14377DA80 {
void* sub_0000000140F49F50(void*, void*, void*);
unsigned long long sub_000000014358F4C0(unsigned char*, void*);

static __forceinline void* sub_000000014377DA80(long long dst, long long len, void** pArg3)
{
    long long length = (long long)sub_0000000140F49F50((void*)dst, (void*)len, *pArg3);
    if ((unsigned long long)length < len)
    {
        dst += length;
        len -= length;
    }
    else
        len = 0;
    return (void*)(length + sub_000000014358F4C0((unsigned char*)dst, (void*)len));
}

}
namespace dbg_14377B960 {
static __forceinline void* sub_000000014054BAC0(void* a0, void* a1, void* a2) { dbg_14054BAC0::sub_000000014054BAC0((void*)a0, (void*)a1, (void*)a2); return (void*)0; }
static __forceinline void* sub_000000014377DA80(long long a0, long long a1, void** a2) { return (void*)dbg_14377DA80::sub_000000014377DA80((long long)a0, (long long)a1, (void**)a2); }

static __forceinline void* sub_000000014377B960(void* dst, void* len, void* pArg3, void* pArg4)
{
    unsigned long long length = (unsigned long long)sub_000000014054BAC0(dst, len, pArg3);
    if ((void*)length < len)
    {
        dst = (char*)dst + length;
        len = (char*)len - length;
    }
    else
    {
        len = 0;
    }
    return (void*)(length + (long long)sub_000000014377DA80((long long)dst, (long long)len, (void**)pArg4));
}

}
namespace dbg_14377E5F0 {
static __forceinline void* sub_000000014377B960(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_14377B960::sub_000000014377B960((void*)a0, (void*)a1, (void*)a2, (void*)a3); }

static __forceinline void* sub_000000014377E5F0(void** dst, void* len, void* pArg3, void* pArg4)
{
    return sub_000000014377B960(*dst, len, pArg3, pArg4);
}

}
namespace dbg_14072C380 {
void sub_000000014072BD90(void*, void*, void*);

static __forceinline void sub_000000014072C380(void* pArg1, void* pArg2, void* pArg3)
{
    sub_000000014072BD90(pArg1, pArg2, pArg3);
}

}
namespace dbg_14377B8A0 {
static __forceinline void* sub_000000014054BAC0(void* a0, void* a1, void* a2) { dbg_14054BAC0::sub_000000014054BAC0((void*)a0, (void*)a1, (void*)a2); return (void*)0; }
void* sub_000000014377D8F0(long long, long long, void**);

static __forceinline void* sub_000000014377B8A0(void* dst, void* len, void* pArg3, void* pArg4)
{
    unsigned long long length = (unsigned long long)sub_000000014054BAC0(dst, len, pArg3);
    if ((void*)length < len)
    {
        dst = (char*)dst + length;
        len = (char*)len - length;
    }
    else
    {
        len = 0;
    }
    return (void*)(length + (long long)sub_000000014377D8F0((long long)dst, (long long)len, (void**)pArg4));
}

}
namespace dbg_14377DB40 {
struct Object_14358B120;
struct Object_14358B120
{
    void* p00;                          // 0x00
};

static __forceinline void* sub_000000014072C380(void* a0, void* a1, void* a2) { dbg_14072C380::sub_000000014072C380((void*)a0, (void*)a1, (void*)a2); return (void*)0; }
static __forceinline void* sub_000000014377B8A0(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_14377B8A0::sub_000000014377B8A0((void*)a0, (void*)a1, (void*)a2, (void*)a3); }

static __forceinline void* sub_000000014377DB40(void* dst, void* len, Object_14358B120* pArg3, void* pArg4, void* pArg5)
{
    unsigned long long length = (unsigned long long)sub_000000014072C380(dst, len, pArg3->p00);
    if ((void*)length < len)
    {
        dst = (char*)dst + length;
        len = (char*)len - length;
    }
    else
    {
        len = 0;
    }
    return (void*)(length + (long long)sub_000000014377B8A0(dst, len, pArg4, pArg5));
}

}
namespace dbg_14377EB50 {
struct Object_14377E690;
struct Object_14377E690
{
    void* p00;                          // 0x00
};

static __forceinline void* sub_000000014377DB40(void* a0, void* a1, void* a2, void* a3, void* a4) { return (void*)dbg_14377DB40::sub_000000014377DB40((void*)a0, (void*)a1, (dbg_14377DB40::Object_14358B120*)a2, (void*)a3, (void*)a4); }

static __forceinline void* sub_000000014377EB50(Object_14377E690* dst, void* len, void* pArg3, void* pArg4, void* pArg5)
{
    return sub_000000014377DB40(dst->p00, len, pArg3, pArg4, pArg5);
}

}
namespace dbg_1437789F0 {
static __forceinline void* bcStrCat(void* a0, void* a1, void* a2) { return (void*)dbg_143776B80::sub_0000000143776B80((void*)a0, (void*)a1, (void*)a2); }
static __forceinline void sub_0000000143779720(void* a0, void* a1, void* a2) { dbg_143779720::sub_0000000143779720((void*)a0, (void*)a1, (unsigned long long)(unsigned long long)a2); }
static __forceinline void* sub_000000014377E5F0(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_14377E5F0::sub_000000014377E5F0((void**)a0, (void*)a1, (void*)a2, (void*)a3); }
static __forceinline void* sub_000000014377EB50(void* a0, void* a1, void* a2, void* a3, void* a4) { return (void*)dbg_14377EB50::sub_000000014377EB50((dbg_14377EB50::Object_14377E690*)a0, (void*)a1, (void*)a2, (void*)a3, (void*)a4); }

static __forceinline void* sub_00000001437789F0(long long dst, long long dstLen, unsigned long long value)
{
    unsigned long long nLocal1 = value;
    long long len = (long long)sub_000000014377EB50(&dst, (void*)dstLen, &value, (void*)" (", &nLocal1);
    if (value >> 63)
    {
        unsigned long long nLocal3 = value;
        long long nLocal4;
        if ((unsigned long long)len < dstLen)
            nLocal4 = dstLen - len;
        else
            nLocal4 = 0;
        long long nLocal5 = dst + len;
        len += (long long)sub_000000014377E5F0(&nLocal5, (void*)nLocal4, (void*)", ", &nLocal3);
    }
    sub_0000000143779720((void*)dst, (void*)dstLen, (void*)value);
    return bcStrCat((void*)dst, (void*)dstLen, (void*)")");
}

}
namespace dbg_143777990 {
static __forceinline void sub_00000001437789F0(void* a0, void* a1, void* a2) { dbg_1437789F0::sub_00000001437789F0((long long)(unsigned long long)a0, (long long)(unsigned long long)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline void sub_0000000143777990(void* pArg1, void* pArg2, void* pArg3)
{
    sub_00000001437789F0(pArg1, pArg2, pArg3);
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
namespace dbg_1403350B0 {
struct Object_14034D850;
struct Object_14034D850
{
    long long n00;                          // 0x00
    long long n08;                          // 0x08
    long long n10;                          // 0x10
};

static __forceinline void* sub_0000000143777990(void* a0, void* a1, void* a2) { dbg_143777990::sub_0000000143777990((void*)a0, (void*)a1, (void*)a2); return (void*)0; }
static __forceinline void sub_0000000143777CD0(void* a0) { dbg_143777CD0::sub_0000000143777CD0((dbg_143777CD0::Object_143777CD0*)a0); }
static __forceinline void sub_0000000143777E20(void* a0) { dbg_143777E20::sub_0000000143777E20((dbg_143777E20::Object_143777E20*)a0); }

static __forceinline void sub_00000001403350B0(Object_14034D850* pArg1, void** pArg2)
{
    sub_0000000143777CD0(pArg1);
    sub_0000000143777990((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), *pArg2);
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
namespace dbg_140334F50 {
struct Object_14034D170;
struct Object_14034D170
{
    char* p00;                              // 0x00
    void* p08;                              // 0x08
};

static __forceinline void sub_00000001403350B0(void* a0, void* a1) { dbg_1403350B0::sub_00000001403350B0((dbg_1403350B0::Object_14034D850*)a0, (void**)a1); }

namespace bcDebugArgs {
static __forceinline void Truncate(void* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_0000000140334F50(Object_14034D170* pArg1, void* pArg2, void* pArg3)
{
    if (pArg1->p08 > nullptr && !pArg1->p00[0])
    {
        sub_00000001403350B0(pArg1, pArg2);
        sub_00000001403350B0(pArg1, pArg3);
        bcDebugArgs::Truncate(pArg1);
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
    _mm_mfence();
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
namespace dbg_140334FE0 {
struct D2AssertArgsStrc;
struct D2DetailedAssertSite;
struct Object_14034D200;
struct Object_14034D200_1;
struct Object_14034D200_1
{
    char _unk0x00[0x20];
};
struct Object_14034D200
{
    char _unk0x00[0x1000];
};
struct D2DetailedAssertSite
{
    char _unk0x00[0x10];
    void* p10;                              // 0x10
};

static __forceinline void* sub_0000000140335480(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_140335480::sub_0000000140335480((dbg_140335480::Object_140335480*)a0, (void*)a1, (void*)a2, (void*)a3); }
static __forceinline void* sub_0000000140334F50(void* a0, void* a1, void* a2) { return (void*)dbg_140334F50::sub_0000000140334F50((dbg_140334F50::Object_14034D170*)a0, (void*)a1, (void*)a2); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void sub_0000000140334FE0(D2DetailedAssertSite* pArg1, void* pArg2, void* pArg3)
{
    Object_14034D200 tLocal1;
    Object_14034D200_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_0000000140334F50(pLocal3, pArg2, pArg3);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_1404C8A50 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline bool sub_0000000140334FE0(D2AssertSite* a0, const unsigned long long& a1, const unsigned long long& a2) { dbg_140334FE0::sub_0000000140334FE0((dbg_140334FE0::D2DetailedAssertSite*)a0, (void*)&a1, (void*)&a2); return (bool)0; }

struct Element_1403571F0
{
    char aData[0x48];
};
struct Vector_1403571F0
{
    Element_1403571F0* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_1403571F0& operator[](unsigned long long n);
};

__forceinline Element_1403571F0& Vector_1403571F0::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

static __forceinline bool sub_000000014036B040()
{
    Settings_077F30* pSettings = g_0000000141D22448;
    return pSettings && *((unsigned char*)pSettings + 0x5C) == 1;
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
namespace dbg_14034D850 {
struct Object_14034D850;
struct Object_14034D850
{
    long long n00;                          // 0x00
    long long n08;                          // 0x08
    long long n10;                          // 0x10
};

static __forceinline void* sub_0000000143777530(void* a0, void* a1, void* a2) { return (void*)dbg_143777530::sub_0000000143777530((void*)a0, (void*)a1, (void*)a2); }
static __forceinline void sub_0000000143777CD0(void* a0) { dbg_143777CD0::sub_0000000143777CD0((dbg_143777CD0::Object_143777CD0*)a0); }
static __forceinline void sub_0000000143777E20(void* a0) { dbg_143777E20::sub_0000000143777E20((dbg_143777E20::Object_143777E20*)a0); }

static __forceinline void sub_000000014034D850(Object_14034D850* pArg1, void** pArg2)
{
    sub_0000000143777CD0(pArg1);
    sub_0000000143777530((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), *pArg2);
    sub_0000000143777E20(pArg1);
}

}
namespace dbg_14034D530 {
struct Object_14034D170;
struct Object_14034D170
{
    char* p00;                              // 0x00
    void* p08;                              // 0x08
};

static __forceinline void sub_00000001403350B0(void* a0, void* a1) { dbg_1403350B0::sub_00000001403350B0((dbg_1403350B0::Object_14034D850*)a0, (void**)a1); }
static __forceinline void sub_000000014034D850(void* a0, void* a1) { dbg_14034D850::sub_000000014034D850((dbg_14034D850::Object_14034D850*)a0, (void**)a1); }
namespace bcDebugArgs {
static __forceinline void Truncate(void* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_000000014034D530(Object_14034D170* pArg1, void* pArg2, void* pArg3)
{
    if (pArg1->p08 > nullptr && !pArg1->p00[0])
    {
        sub_000000014034D850(pArg1, pArg2);
        sub_00000001403350B0(pArg1, pArg3);
        bcDebugArgs::Truncate(pArg1);
    }
    return pArg1->p00;
}

}
namespace dbg_14034D5C0 {
struct D2AssertArgsStrc;
struct D2DetailedAssertSite;
struct Object_14034D200;
struct Object_14034D200_1;
struct Object_14034D200_1
{
    char _unk0x00[0x20];
};
struct Object_14034D200
{
    char _unk0x00[0x1000];
};
struct D2DetailedAssertSite
{
    char _unk0x00[0x10];
    void* p10;                              // 0x10
};

static __forceinline void* sub_0000000140335480(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_140335480::sub_0000000140335480((dbg_140335480::Object_140335480*)a0, (void*)a1, (void*)a2, (void*)a3); }
static __forceinline void* sub_000000014034D530(void* a0, void* a1, void* a2) { return (void*)dbg_14034D530::sub_000000014034D530((dbg_14034D530::Object_14034D170*)a0, (void*)a1, (void*)a2); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void sub_000000014034D5C0(D2DetailedAssertSite* pArg1, void* pArg2, void* pArg3)
{
    Object_14034D200 tLocal1;
    Object_14034D200_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_000000014034D530(pLocal3, pArg2, pArg3);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_140352640 {
static __forceinline void* sub_0000000140352640(void** pArg1, void** pArg2)
{
    void** pLocal1 = *pArg1 < *pArg2 ? pArg1 : pArg2;
    return pLocal1;
}

}
namespace dbg_140362290 {
static __forceinline void* sub_0000000140362290(char* pArg1)
{
    char* pLocal1 = pArg1;
    while (*pLocal1)
    {
        ++pLocal1;
    }
    return (void*)((long long)pLocal1 - (long long)pArg1);
}

}
namespace dbg_140352990 {
static __forceinline void* sub_0000000140352640(void* a0, void* a1) { return (void*)dbg_140352640::sub_0000000140352640((void**)a0, (void**)a1); }
static __forceinline void* sub_0000000140362290(void* a0) { return (void*)dbg_140362290::sub_0000000140362290((char*)a0); }

static __forceinline void* sub_0000000140352990(unsigned char* pArg1, unsigned char* pArg2)
{
    unsigned char* pLocal1 = pArg1;
    unsigned char* pLocal2 = pArg2;
    void* pLocal3 = (void*)127;
    void* pLocal4 = sub_0000000140362290(pLocal2);
    unsigned long long nLocal5 = *(unsigned long long*)sub_0000000140352640(&pLocal4, &pLocal3);
    while (nLocal5-- > 0)
    {
        unsigned char nLocal6 = *pLocal2;
        ++pLocal2;
        *pLocal1 = nLocal6;
        ++pLocal1;
    }
    *pLocal1 = 0;
    return (void*)nLocal5;
}

}
namespace dbg_140362210 {
static __forceinline unsigned long long sub_0000000140362210(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_0000000140362210(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

}
namespace dbg_14035A890 {
static __forceinline unsigned long long CUNIT_GetPlayerUnit(char const* a0, unsigned long long a1) { return (unsigned long long)dbg_140362210::sub_0000000140362210((const char*)a0, (unsigned long long)a1); }

static __forceinline void* sub_000000014035A890(void* pArg1, void* pArg2)
{
    return (void*)CUNIT_GetPlayerUnit((char const*)pArg2, -3750763034362895579LL);
}

}
namespace dbg_14035E630 {
struct sub_000000014035E630_Object
{
    long long field;    // +0x0
};

static __forceinline bool sub_000000014035E630(sub_000000014035E630_Object* pObject)
{
    return pObject->field != 0;
}

}
namespace dbg_140362310 {
static __forceinline bool bcIsStrNullOrEmpty(char* pArg1)
{
    return !pArg1 || !*pArg1;
}

}
namespace dbg_140355B70 {
#define BC_ASSERT_HAND(expr, captures, text, message, report, ...) (true)
#define BC_ASSERT(...) ((void)0)
#define D2_CAPTURES(...) __VA_ARGS__
struct Reported
{
    char n00;
};

struct D2AssertSite;
struct Object_140355B70;
struct Object_140355B70_1;
struct Object_140355B70
{
    void* p00;                          // 0x00
    unsigned char n08;                  // 0x08
};
struct Object_140355B70_1
{
};

static __forceinline bool sub_000000014034D5C0(D2AssertSite* a0, const void* a1, const void* a2) { dbg_14034D5C0::sub_000000014034D5C0((dbg_14034D5C0::D2DetailedAssertSite*)a0, (void*)a1, (void*)a2); return (bool)0; }
static __forceinline void* sub_0000000140352990(unsigned char* a0, unsigned char* a1) { return (void*)dbg_140352990::sub_0000000140352990((unsigned char*)a0, (unsigned char*)a1); }
static __forceinline void* sub_000000014035A890(void* a0, void* a1) { return (void*)dbg_14035A890::sub_000000014035A890((void*)a0, (void*)a1); }
static __forceinline bool sub_000000014035E630(void* a0) { return dbg_14035E630::sub_000000014035E630((dbg_14035E630::sub_000000014035E630_Object*)a0); }
static __forceinline bool bcIsStrNullOrEmpty(char* a0) { return dbg_140362310::bcIsStrNullOrEmpty((char*)a0); }

static __forceinline void* sub_0000000140355B70(Object_140355B70* pArg1, void* pArg2)
{
    pArg1->p00 = 0;
    __stosb((unsigned char*)(&pArg1->n08), 0, 128);
    if (!bcIsStrNullOrEmpty((char*)pArg2))
    {
        Object_140355B70_1 tLocal1 = {};
        pArg1->p00 = sub_000000014035A890(&tLocal1, pArg2);
    }
    BC_ASSERT_HAND((bcIsStrNullOrEmpty((char*)pArg2) || sub_000000014035E630(pArg1)), (&c0 = *(const char*)(&pArg2), &c1 = *(const Reported*)pArg1), "bcIsStrNullOrEmpty(str) || IsValid()", "str\0hash", sub_000000014034D5C0, &c0, &c1.n00);
    sub_0000000140352990(&pArg1->n08, (unsigned char*)pArg2);
    return pArg1;
}
#undef BC_ASSERT_HAND
#undef BC_ASSERT
#undef D2_CAPTURES
}
namespace dbg_14035B680 {
static __forceinline void* sub_0000000140355B70(void* a0, void* a1) { return (void*)dbg_140355B70::sub_0000000140355B70((dbg_140355B70::Object_140355B70*)a0, (void*)a1); }

static __forceinline void* sub_000000014035B680(void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140355B70(pArg1, pArg2);
    return pArg1;
}

}
namespace dbg_140727680 {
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

static __forceinline void sub_0000000140727680(Object_14034D690* pArg1, void* pArg2)
{
    sub_0000000143777CD0(pArg1);
    sub_0000000143777530((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), pArg2);
    sub_0000000143777E20(pArg1);
}

}
namespace dbg_1407273E0 {
struct Object_143777E80;
struct Object_14034D040;
struct Object_14034D040
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_0000000140727680(void* a0, void* a1) { dbg_140727680::sub_0000000140727680((dbg_140727680::Object_14034D690*)a0, (void*)a1); }
namespace bcDebugArgs {
static __forceinline void Truncate(Object_143777E80* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_00000001407273E0(Object_14034D040* pArg1, void* pArg2)
{
    if (pArg1->n08 > 0 && !(char)((unsigned char*)pArg1->p00)[0])
    {
        sub_0000000140727680(pArg1, pArg2);
        bcDebugArgs::Truncate((Object_143777E80*)pArg1);
    }
    return pArg1->p00;
}

}
namespace dbg_140727450 {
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
static __forceinline void* sub_00000001407273E0(void* a0, void* a1) { return (void*)dbg_1407273E0::sub_00000001407273E0((dbg_1407273E0::Object_14034D040*)a0, (void*)a1); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void D2_ReportAssertMessage(D2DetailedAssertSite* pArg1, void* pArg2)
{
    Object_140366150 tLocal1;
    Object_140366150_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_00000001407273E0(pLocal3, pArg2);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_140836200 {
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

static __forceinline void sub_0000000140836200(Object_14034D690* pArg1, void* pArg2)
{
    sub_0000000143777CD0(pArg1);
    sub_0000000143777530((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), pArg2);
    sub_0000000143777E20(pArg1);
}

}
namespace dbg_1415963C0 {
struct Object_143777E80;
struct Object_14034D040;
struct Object_14034D040
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_0000000140836200(void* a0, void* a1) { dbg_140836200::sub_0000000140836200((dbg_140836200::Object_14034D690*)a0, (void*)a1); }
namespace bcDebugArgs {
static __forceinline void Truncate(Object_143777E80* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_00000001415963C0(Object_14034D040* pArg1, void* pArg2)
{
    if (pArg1->n08 > 0 && !(char)((unsigned char*)pArg1->p00)[0])
    {
        sub_0000000140836200(pArg1, pArg2);
        bcDebugArgs::Truncate((Object_143777E80*)pArg1);
    }
    return pArg1->p00;
}

}
namespace dbg_141596430 {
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
static __forceinline void* sub_00000001415963C0(void* a0, void* a1) { return (void*)dbg_1415963C0::sub_00000001415963C0((dbg_1415963C0::Object_14034D040*)a0, (void*)a1); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void D2_ReportAssertMessage(D2DetailedAssertSite* pArg1, void* pArg2)
{
    Object_140366150 tLocal1;
    Object_140366150_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_00000001415963C0(pLocal3, pArg2);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_140338050 {
static __forceinline void* sub_0000000140338050(void* pArg1, unsigned char nArg2)
{
    return memcpy(pArg1, (const void*)(&nArg2), 1);
}

}
namespace dbg_140338080 {
static __forceinline void* sub_0000000140338080(void* pArg1, void* pArg2)
{
    return memcpy(pArg1, (const void*)(&pArg2), 8);
}

}
namespace dbg_1403380C0 {
static __forceinline void* sub_00000001403380C0(void* pArg1, void* pArg2)
{
    return memcpy(pArg1, (const void*)(&pArg2), 8);
}

}
namespace dbg_140338260 {
static __forceinline void* sub_0000000140338260(void* pValue)
{
    return pValue;
}

}
namespace dbg_14033EA30 {
struct Object_14033E990;
struct Object_14033E990_1;
struct Object_14033E990
{
    unsigned char n00;                  // 0x00
};
struct Object_14033E990_1
{
    void* p00;                          // 0x00
};

static __forceinline void* sub_0000000140338260(void* a0) { return (void*)dbg_140338260::sub_0000000140338260((void*)a0); }
namespace std {
void sub_000000014033CF20(int);
}

static __forceinline void* sub_000000014033EA30(Object_14033E990* pArg1, int nArg2)
{
    Object_14033E990_1* pLocal1 = (Object_14033E990_1*)sub_0000000140338260(&pArg1->n00);
    void* pLocal2 = pLocal1->p00;
    std::sub_000000014033CF20(nArg2);
    return pLocal2;
}

}
namespace dbg_14033BD10 {
struct Object_14033BD10;
struct Object_14033BD10
{
    char _unk0x00[0x120];
    unsigned char n120;                     // 0x120
};

static __forceinline void* sub_000000014033EA30(void* a0, int a1) { return (void*)dbg_14033EA30::sub_000000014033EA30((dbg_14033EA30::Object_14033E990*)a0, a1); }

static __forceinline void* sub_000000014033BD10(Object_14033BD10* pArg1)
{
    void* pLocal1 = &pArg1->n120;
    return sub_000000014033EA30(pLocal1, 2);
}

}
namespace dbg_14033C580 {
static __forceinline unsigned long long sub_000000014033C580()
{
    return __rdtsc();
}

}
namespace dbg_1403381D0 {
static __forceinline void* sub_00000001403381D0(void* pValue)
{
    return pValue;
}

}
namespace dbg_14033EA80 {
struct Object_14033EA80;
struct Object_14033EA80_1;
struct Object_14033EA80
{
    unsigned char n00;                  // 0x00
};
struct Object_14033EA80_1
{
    unsigned char n00;                  // 0x00
};

static __forceinline void* sub_00000001403381D0(void* a0) { return (void*)dbg_1403381D0::sub_00000001403381D0((void*)a0); }
namespace std {
void sub_000000014033CF20(int);
}

static __forceinline bool sub_000000014033EA80(Object_14033EA80* pArg1, int nArg2)
{
    Object_14033EA80_1* pLocal1 = (Object_14033EA80_1*)sub_00000001403381D0(&pArg1->n00);
    unsigned char nLocal2 = pLocal1->n00;
    std::sub_000000014033CF20(nArg2);
    return *(bool*)&nLocal2;
}

}
namespace dbg_14033C620 {
struct Object_14033C620;
struct Object_14033C620
{
    char _unk0x00[0x118];
    unsigned char n118;                     // 0x118
};

static __forceinline bool sub_000000014033EA80(void* a0, int a1) { return dbg_14033EA80::sub_000000014033EA80((dbg_14033EA80::Object_14033EA80*)a0, a1); }

static __forceinline bool sub_000000014033C620(Object_14033C620* pArg1)
{
    void* pLocal1 = &pArg1->n118;
    return sub_000000014033EA80(pLocal1, 2);
}

}
namespace dbg_14033ACC0 {
struct Object_14033ACC0;
struct Object_14033ACC0
{
    char _unk0x00[0x20];
};

static __forceinline void* sub_000000014033ACC0(Object_14033ACC0* pArg1, void* pArg2)
{
    return &pArg1[(long long)pArg2 & 0x7F];
}

}
namespace dbg_14033DF60 {
static __forceinline int sub_000000014033DF60(unsigned char nValue)
{
    return nValue;
}

}
namespace dbg_14033FEB0 {
struct Object_14033FEB0;
struct Object_14033FEB0
{
    void* _unk0x00[2];
};

static __forceinline void sub_000000014033FEB0(int nArg1)
{
    if (!nArg1)
    {
        return;
    }
    if (nArg1 == 5)
    {
        Object_14033FEB0 tLocal1;
        _InterlockedIncrement((volatile long*)(&tLocal1));
    }
}

}
namespace dbg_14033E810 {
struct Object_14033E810;
struct Object_14033E810
{
    char _unk0x00[0x1008];
    unsigned char n1008;                    // 0x1008
    char _unk0x1009[0x7];
    unsigned char an1010[1];                // 0x1010
};

static __forceinline void* sub_000000014033EA30(void* a0, int a1) { return (void*)dbg_14033EA30::sub_000000014033EA30((dbg_14033EA30::Object_14033E990*)a0, a1); }
static __forceinline bool sub_000000014033EA80(void* a0, int a1) { return dbg_14033EA80::sub_000000014033EA80((dbg_14033EA80::Object_14033EA80*)a0, a1); }
static __forceinline void sub_000000014033FEB0(int a0) { dbg_14033FEB0::sub_000000014033FEB0(a0); }
#define _wassert(...) ((void)0)

static __forceinline unsigned char sub_000000014033E810(Object_14033E810* pArg1)
{
    if (0)
    {
        for (long long nLocal1 = 0; (unsigned long long)nLocal1 < 128; ++nLocal1)
        {
            void* pLocal2;
            if (!(pLocal2 = &pArg1->an1010[nLocal1], sub_000000014033EA80(pLocal2, 0)))
                return 0;
        }
        sub_000000014033FEB0(2);
        return 1;
    }
    else
    {
        void* pLocal3 = &pArg1->n1008;
        if (sub_000000014033EA30(pLocal3, 0) == (void*)128)
        {
            sub_000000014033FEB0(2);
            return 1;
        }
        void* pLocal4 = &pArg1->n1008;
        (void)(sub_000000014033EA30(pLocal4, 0) <= (void*)128 || (_wassert((wchar_t const*)L"elementsCompletelyDequeued.load(std::memory_order_relaxed) <= BLOCK_SIZE", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tracy\\787cf66\\client\\tracy_concurrentqueue.h", 901), 0));
        return 0;
    }
}
#undef _wassert
}
namespace dbg_140338240 {
static __forceinline void* sub_0000000140338240(void* pValue)
{
    return pValue;
}

}
namespace dbg_14033E9E0 {
struct Object_14033E990;
struct Object_14033E990_1;
struct Object_14033E990
{
    unsigned char n00;                  // 0x00
};
struct Object_14033E990_1
{
    void* p00;                          // 0x00
};

static __forceinline void* sub_0000000140338240(void* a0) { return (void*)dbg_140338240::sub_0000000140338240((void*)a0); }
namespace std {
void sub_000000014033CF20(int);
}

static __forceinline void* sub_000000014033E9E0(Object_14033E990* pArg1, int nArg2)
{
    Object_14033E990_1* pLocal1 = (Object_14033E990_1*)sub_0000000140338240(&pArg1->n00);
    void* pLocal2 = pLocal1->p00;
    std::sub_000000014033CF20(nArg2);
    return pLocal2;
}

}
namespace dbg_140335550 {
static __forceinline void* sub_0000000140335550(void* pUnused0, void* pValue)
{
    return pValue;
}

}
namespace dbg_1403374C0 {
static __forceinline void* sub_00000001403374C0(unsigned long long nArg1)
{
    void* pLocal1 = (void*)8;
    return (void*)(nArg1 + (8 - nArg1 % 8) % 8);
}

}
namespace dbg_140339630 {
static __forceinline void* sub_0000000140339630(void* pArg1)
{
    __stosb((unsigned char*)pArg1, 0, 8);
    return pArg1;
}

}
namespace dbg_14033A070 {
struct Object_140385960;
struct Object_140385960
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void* InlineString16(void* a0) { return (void*)dbg_140339630::sub_0000000140339630((void*)a0); }

static __forceinline void* sub_000000014033A070(Object_140385960* pArg1)
{
    InlineString16(&pArg1->n08);
    return pArg1;
}

}
namespace dbg_1439D5C60 {
void* sub_00000001439D9140(void*);

static __forceinline void* sub_00000001439D5C60(void* pArg1)
{
    void* pLocal1 = sub_00000001439D9140(pArg1);
    return pLocal1;
}

}
namespace dbg_140336890 {
struct UNIT;

static __forceinline UNIT* sub_00000001439D5C60(UNIT* a0) { return (UNIT*)dbg_1439D5C60::sub_00000001439D5C60((void*)a0); }

static __forceinline UNIT* sub_0000000140336890(UNIT* pUnit)
{
    return sub_00000001439D5C60(pUnit);
}

}
namespace dbg_14033EB00 {
struct UNIT;

static __forceinline UNIT* sub_0000000140336890(UNIT* a0) { return (UNIT*)dbg_140336890::sub_0000000140336890((dbg_140336890::UNIT*)a0); }

static __forceinline UNIT* sub_000000014033EB00(UNIT* pUnit)
{
    return sub_0000000140336890(pUnit);
}

}
namespace dbg_140338230 {
static __forceinline void* sub_0000000140338230(void* pValue)
{
    return pValue;
}

}
namespace dbg_1403382D0 {
static __forceinline long long sub_00000001403382D0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_14033F490 {
struct Object_14033F2D0;
struct Object_14033F2D0
{
    unsigned char n00;                  // 0x00
};

static __forceinline void* sub_0000000140338230(void* a0) { return (void*)dbg_140338230::sub_0000000140338230((void*)a0); }
static __forceinline long long sub_00000001403382D0(char* a0) { return (long long)dbg_1403382D0::sub_00000001403382D0((char*)a0); }

static __forceinline void sub_000000014033F490(Object_14033F2D0* pArg1, void* pArg2)
{
    void* pLocal1 = sub_0000000140338230(&pArg1->n00);
    void* pLocal2 = (void*)sub_00000001403382D0((char*)(&pArg2));
    (long long)_InterlockedExchangePointer((void* volatile*)pLocal1, pLocal2);
}

}
namespace dbg_14033F4F0 {
extern "C" void __iso_volatile_store64(volatile long long*, long long);

struct Object_14033F4F0;
struct Object_14033F4F0_1;
struct Object_14033F4F0_2;
struct Object_14033F4F0
{
    unsigned char n00;                  // 0x00
};
struct Object_14033F4F0_1
{
    void* p00;                          // 0x00
};
struct Object_14033F4F0_2
{
    void* _unk0x00[1];
};

static __forceinline void* sub_0000000140338230(void* a0) { return (void*)dbg_140338230::sub_0000000140338230((void*)a0); }
static __forceinline void* sub_00000001403382D0(void* a0) { return (void*)(unsigned long long)dbg_1403382D0::sub_00000001403382D0((char*)a0); }
static __forceinline void sub_000000014033F490(void* a0, void* a1) { dbg_14033F490::sub_000000014033F490((dbg_14033F490::Object_14033F2D0*)a0, (void*)a1); }
extern "C" void _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned long long);
int sub_0000000143A6E8E0(int, char const*, int, char const*, char const*, ...);

static __forceinline void sub_000000014033F4F0(Object_14033F4F0* pArg1, void* pArg2, int nArg3)
{
    Object_14033F4F0_1* pLocal1 = (Object_14033F4F0_1*)sub_0000000140338230(&pArg1->n00);
    void* pLocal2 = sub_00000001403382D0(&pArg2);
    switch (nArg3)
    {
    case 0:
        __iso_volatile_store64((volatile long long*)pLocal1, (long long)pLocal2);
        break;
    case 3:
        __iso_volatile_store64((volatile long long*)pLocal1, (long long)pLocal2);
        break;
    case 1:
    case 2:
    case 4:
    default:
        do
        {
            sub_0000000143A6E8E0(2, "C:\\Program Files (x86)\\Microsoft Visual Studio\\2019\\Professional\\VC\\Tools\\MSVC\\14.28.29910\\include\\atomic", 0x412, 0, "%s", (void*)"Invalid memory order") != 1 || (__debugbreak(), 0);
            _invalid_parameter(L"\"Invalid memory order\"", L"std::_Atomic_storage<struct tracy::moodycamel::ConcurrentQueue<struct tracy::QueueItem,struct tracy::moodycamel::ConcurrentQueueDefaultTraits>::ExplicitProducer::BlockIndexHeader *,8>::store", L"C:\\Program Files (x86)\\Microsoft Visual Studio\\2019\\Professional\\VC\\Tools\\MSVC\\14.28.29910\\include\\atomic", 0x412, 0);
        } while (false);
    case 5:
        sub_000000014033F490(pArg1, pArg2);
    }
}

}
namespace dbg_140338250 {
static __forceinline void* sub_0000000140338250(void* pValue)
{
    return pValue;
}

}
namespace dbg_1403382F0 {
static __forceinline long long sub_00000001403382F0(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_14033F650 {
struct Object_14033F2D0;
struct Object_14033F2D0
{
    unsigned char n00;                  // 0x00
};

static __forceinline void* sub_0000000140338250(void* a0) { return (void*)dbg_140338250::sub_0000000140338250((void*)a0); }
static __forceinline long long sub_00000001403382F0(char* a0) { return (long long)dbg_1403382F0::sub_00000001403382F0((char*)a0); }

static __forceinline void sub_000000014033F650(Object_14033F2D0* pArg1, void* pArg2)
{
    void* pLocal1 = sub_0000000140338250(&pArg1->n00);
    void* pLocal2 = (void*)sub_00000001403382F0((char*)(&pArg2));
    (long long)_InterlockedExchangePointer((void* volatile*)pLocal1, pLocal2);
}

}
namespace dbg_14033F6B0 {
extern "C" void __iso_volatile_store64(volatile long long*, long long);

struct Object_14033F6B0;
struct Object_14033F6B0_1;
struct Object_14033F6B0_2;
struct Object_14033F6B0
{
    unsigned char n00;                  // 0x00
};
struct Object_14033F6B0_1
{
    void* p00;                          // 0x00
};
struct Object_14033F6B0_2
{
    void* _unk0x00[1];
};

static __forceinline long long* sub_0000000140338250(void* a0) { return (long long*)dbg_140338250::sub_0000000140338250((void*)a0); }
static __forceinline void* sub_00000001403382F0(void* a0) { return (void*)(unsigned long long)dbg_1403382F0::sub_00000001403382F0((char*)a0); }
static __forceinline void sub_000000014033F650(void* a0, void* a1) { dbg_14033F650::sub_000000014033F650((dbg_14033F650::Object_14033F2D0*)a0, (void*)a1); }
extern "C" void _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned long long);
int sub_0000000143A6E8E0(int, char const*, int, char const*, char const*, ...);

static __forceinline void sub_000000014033F6B0(Object_14033F6B0* pArg1, void* pArg2, int nArg3)
{
    Object_14033F6B0_1* pLocal1 = (Object_14033F6B0_1*)sub_0000000140338250(&pArg1->n00);
    void* pLocal2 = sub_00000001403382F0(&pArg2);
    switch (nArg3)
    {
    case 0:
        __iso_volatile_store64((volatile long long*)pLocal1, (long long)pLocal2);
        break;
    case 3:
        __iso_volatile_store64((volatile long long*)pLocal1, (long long)pLocal2);
        break;
    case 1:
    case 2:
    case 4:
    default:
        do
        {
            sub_0000000143A6E8E0(2, "C:\\Program Files (x86)\\Microsoft Visual Studio\\2019\\Professional\\VC\\Tools\\MSVC\\14.28.29910\\include\\atomic", 0x412, 0, "%s", (void*)"Invalid memory order") != 1 || (__debugbreak(), 0);
            _invalid_parameter(L"\"Invalid memory order\"", L"std::_Atomic_storage<unsigned __int64,8>::store", L"C:\\Program Files (x86)\\Microsoft Visual Studio\\2019\\Professional\\VC\\Tools\\MSVC\\14.28.29910\\include\\atomic", 0x412, 0);
        } while (false);
    case 5:
        sub_000000014033F650(pArg1, pArg2);
    }
}

}
namespace dbg_14033EB80 {
struct Object_14033EB80;
struct Object_14033EB80_1;
struct Object_14033EB80_2;
struct Object_14033EB80_3;
struct Object_14033EB80_3
{
    unsigned long long n00;                 // 0x00
    unsigned char n08;                      // 0x08
    char _unk0x09[0x7];
    Object_14033EB80_2* p10;                // 0x10
    Object_14033EB80_1* p18;                // 0x18
};
struct Object_14033EB80_2
{
    char _unk0x00[0x10];
};
struct Object_14033EB80_1
{
    char _unk0x00[0x20];
    unsigned char n20;                      // 0x20
};
struct Object_14033EB80
{
    char _unk0x00[0x58];
    unsigned char n58;                      // 0x58
    char _unk0x59[0x7];
    long long n60;                          // 0x60
    unsigned long long n68;                 // 0x68
    long long n70;                          // 0x70
    Object_14033EB80_2* p78;                // 0x78
    Object_14033EB80_1* p80;                // 0x80
};

static __forceinline void* sub_0000000140335550(void* a0, void* a1) { return (void*)dbg_140335550::sub_0000000140335550((void*)a0, (void*)a1); }
static __forceinline void* sub_00000001403374C0(void* a0) { return (void*)dbg_1403374C0::sub_00000001403374C0((unsigned long long)(unsigned long long)a0); }
static __forceinline void* sub_000000014033A070(void* a0) { return (void*)dbg_14033A070::sub_000000014033A070((dbg_14033A070::Object_140385960*)a0); }
static __forceinline void* sub_000000014033EB00(void* a0) { return (void*)dbg_14033EB00::sub_000000014033EB00((dbg_14033EB00::UNIT*)a0); }
static __forceinline void sub_000000014033F4F0(void* a0, void* a1, int a2) { dbg_14033F4F0::sub_000000014033F4F0((dbg_14033F4F0::Object_14033F4F0*)a0, (void*)a1, a2); }
static __forceinline void sub_000000014033F6B0(void* a0, void* a1, int a2) { dbg_14033F6B0::sub_000000014033F6B0((dbg_14033F6B0::Object_14033F6B0*)a0, (void*)a1, a2); }

static __forceinline bool sub_000000014033EB80(Object_14033EB80* pArg1, void* pArg2)
{
    long long nLocal1 = pArg1->n68 - 1;
    pArg1->n68 <<= 1;
    Object_14033EB80_1* pLocal2 = (Object_14033EB80_1*)sub_000000014033EB00((void*)(pArg1->n68 * 16 + 39));
    if (!pLocal2)
    {
        pArg1->n68 >>= 1;
        return false;
    }
    Object_14033EB80_2* pLocal3 = (Object_14033EB80_2*)sub_00000001403374C0(&pLocal2->n20);
    long long nLocal4 = 0;
    if (pArg1->n60 != 0)
    {
        long long nLocal5 = pArg1->n70 - pArg1->n60 & nLocal1;
        do
        {
            pLocal3[nLocal4] = pArg1->p78[nLocal5];
            ++nLocal4;
            nLocal5 = nLocal5 + 1 & nLocal1;
        } while (nLocal5 != pArg1->n70);
    }
    void* pLocal6 = sub_0000000140335550((void*)32, pLocal2);
    Object_14033EB80_3* pLocal7 = (Object_14033EB80_3*)sub_000000014033A070(pLocal6);
    pLocal7->n00 = pArg1->n68;
    void* pLocal8 = &pLocal7->n08;
    sub_000000014033F6B0(pLocal8, (char*)pArg2 - 1, 0);
    pLocal7->p10 = pLocal3;
    pLocal7->p18 = pArg1->p80;
    pArg1->n70 = nLocal4;
    pArg1->p78 = pLocal3;
    pArg1->p80 = pLocal2;
    void* pLocal9 = &pArg1->n58;
    sub_000000014033F4F0(pLocal9, pLocal7, 3);
    return true;
}

}
namespace dbg_1403395D0 {
void sub_0000000140339340(void*, int);

static __forceinline void* sub_00000001403395D0(void* pArg1, int nArg2)
{
    sub_0000000140339340(pArg1, nArg2);
    return pArg1;
}

}
namespace dbg_140339600 {
void* sub_00000001403393A0(void*, void*);

static __forceinline void* sub_0000000140339600(void* pArg1, void* pArg2)
{
    sub_00000001403393A0(pArg1, pArg2);
    return pArg1;
}

}
namespace dbg_140339660 {
void* sub_0000000140339370(void*, void*);

static __forceinline void* sub_0000000140339660(void* pArg1, void* pArg2)
{
    sub_0000000140339370(pArg1, pArg2);
    return pArg1;
}

}
namespace dbg_140339690 {
static __forceinline void* sub_0000000140339690(void* pArg1)
{
    __stosb((unsigned char*)pArg1, 0, 1);
    return pArg1;
}

}
namespace dbg_1403396C0 {
void* sub_0000000140339450(void*, unsigned char);

static __forceinline void* sub_00000001403396C0(void* pArg1, unsigned char nArg2)
{
    sub_0000000140339450(pArg1, nArg2);
    return pArg1;
}

}
namespace dbg_14033B950 {
typedef void (*Fn_14033B950)(void*);

static __forceinline void VectorConstructorIterator(long long nArg1, long long nArg2, long long nArg3, Fn_14033B950 pArg4)
{
    while ((unsigned long long)nArg3-- > 0)
    {
        pArg4((void*)nArg1);
        nArg1 += nArg2;
    }
}

}
namespace dbg_140339F70 {
struct Object_140339F70;
struct Object_140339F70
{
    char _unk0x00[0x1000];
    void* p1000;                            // 0x1000
    unsigned char n1008;                    // 0x1008
    char _unk0x1009[0x7];
    unsigned char n1010;                    // 0x1010
    char _unk0x1011[0x3];
    unsigned char n1014;                    // 0x1014
    char _unk0x1015[0x3];
    unsigned char n1018;                    // 0x1018
    char _unk0x1019[0x7];
    unsigned char n1020;                    // 0x1020
    unsigned char n1021;                    // 0x1021
};

static __forceinline void* sub_00000001403395D0(void* a0, int a1) { return (void*)dbg_1403395D0::sub_00000001403395D0((void*)a0, a1); }
static __forceinline void* sub_0000000140339600(void* a0, void* a1) { return (void*)dbg_140339600::sub_0000000140339600((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140339660(void* a0, void* a1) { return (void*)dbg_140339660::sub_0000000140339660((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140339690(void* a0) { return (void*)dbg_140339690::sub_0000000140339690((void*)a0); }
static __forceinline void* sub_00000001403396C0(void* a0, unsigned char a1) { return (void*)dbg_1403396C0::sub_00000001403396C0((void*)a0, (unsigned char)a1); }
static __forceinline void VectorConstructorIterator(void* a0, unsigned long long a1, unsigned long long a2, void(*a3)(void*)) { dbg_14033B950::VectorConstructorIterator((long long)(unsigned long long)a0, (long long)a1, (long long)a2, *(dbg_14033B950::Fn_14033B950*)a3); }

static __forceinline void* sub_0000000140339F70(Object_140339F70* pArg1)
{
    pArg1->p1000 = nullptr;
    void* pLocal1 = &pArg1->n1008;
    sub_0000000140339660(pLocal1, nullptr);
    VectorConstructorIterator(&pArg1->n1010, 1, 1, (void(*)(void*))sub_0000000140339690);
    void* pLocal2 = &pArg1->n1014;
    sub_00000001403395D0(pLocal2, 0);
    void* pLocal3 = &pArg1->n1018;
    sub_0000000140339600(pLocal3, nullptr);
    void* pLocal4 = &pArg1->n1020;
    sub_00000001403396C0(pLocal4, 0);
    pArg1->n1021 = 1;
    return pArg1;
}

}
namespace dbg_140338CB0 {
struct Object_140339F70;

static __forceinline void* sub_0000000140335550(void* a0, void* a1) { return (void*)dbg_140335550::sub_0000000140335550((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140339F70(Object_140339F70* a0) { return (void*)dbg_140339F70::sub_0000000140339F70((dbg_140339F70::Object_140339F70*)a0); }
static __forceinline void* sub_000000014033EB00(void* a0) { return (void*)dbg_14033EB00::sub_000000014033EB00((dbg_14033EB00::UNIT*)a0); }

static __forceinline void* sub_0000000140338CB0()
{
    void* pLocal2 = sub_000000014033EB00((void*)4136);
    void* pLocal1;
    if (pLocal2)
    {
        void* pLocal3 = sub_0000000140335550((void*)4136, pLocal2);
        pLocal1 = sub_0000000140339F70((Object_140339F70*)pLocal3);
    }
    else
    {
        pLocal1 = 0;
    }
    return pLocal1;
}

}
namespace dbg_1436E8A00 {
struct sub_00000001436E8A00_Base
{
    void* pVTable;                                   // +0x00

    sub_00000001436E8A00_Base();
};

extern void* g_0000000148249340[];

struct sub_00000001436E8A00_Object : sub_00000001436E8A00_Base
{
    sub_00000001436E8A00_Object();
};

__forceinline sub_00000001436E8A00_Object::sub_00000001436E8A00_Object()
{
    pVTable = g_0000000148249340;
}

}
namespace dbg_1436E8960 {
struct Allocator_1436E8960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct DefaultAllocator_1436E8960 : Allocator_1436E8960
{
    __forceinline DefaultAllocator_1436E8960() { new (Rel_Place(), (void*)this) dbg_1436E8A00::sub_00000001436E8A00_Object(); }
};

extern DefaultAllocator_1436E8960 g_000000014B07C1F0;

namespace bc {
Allocator_1436E8960* AllocatorInstance();
}

static __forceinline Allocator_1436E8960* bc::AllocatorInstance()
{
    static Allocator_1436E8960* volatile s_pAllocator = new (&g_000000014B07C1F0) DefaultAllocator_1436E8960();
    return s_pAllocator;
}

}
namespace dbg_14033FD90 {
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
static __forceinline IAllocator_415AEB00* sub_00000001436E8960() { return (IAllocator_415AEB00*)dbg_1436E8960::bc::AllocatorInstance(); }

struct Inner_1414727B0
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_1414727B0();
};

struct Outer_1414727B0
{
    char pad00[0x28];
    Inner_1414727B0 tInner;
    ~Outer_1414727B0();
};

__forceinline Outer_1414727B0::~Outer_1414727B0()
{
}

}
namespace dbg_14033EE30 {
static __forceinline void* sub_0000000140338CB0() { return (void*)dbg_140338CB0::sub_0000000140338CB0(); }
static __forceinline void* sub_000000014033FD90(void* a0) { ((dbg_14033FD90::Outer_1414727B0*)a0)->~Outer_1414727B0(); return (void*)0; }
void* sub_000000014033FDC0(void*);

static __forceinline void* sub_000000014033EE30(void* pArg1)
{
    void* pLocal1 = sub_000000014033FDC0(pArg1);
    if (pLocal1)
        return pLocal1;
    pLocal1 = sub_000000014033FD90(pArg1);
    if (pLocal1)
        return pLocal1;
    return sub_0000000140338CB0();
}

}
namespace dbg_14033E190 {
struct Object_14033E190;
struct Object_14033E190_1;
struct Object_14033E190_2;
struct Object_14033E190_3;
struct Object_14033E810;
struct Object_14033E190_3
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};
struct Object_14033E190_2
{
    void* p00;                              // 0x00
    Object_14033E810* p08;                  // 0x08
};
struct Object_14033E190_1
{
    char _unk0x00[0x10];
    long long n10;                          // 0x10
};
struct Object_14033E190
{
    char _unk0x00[0x48];
    Object_14033E810* p48;                  // 0x48
    void* p50;                              // 0x50
    unsigned char n58;                      // 0x58
    char _unk0x59[0x7];
    long long n60;                          // 0x60
    long long n68;                          // 0x68
    long long n70;                          // 0x70
    char _unk0x78[0x8];
    void* p80;                              // 0x80
};
struct Object_14033E810
{
    char _unk0x00[0x1000];
    Object_14033E810* p1000;                // 0x1000
};

static __forceinline unsigned char sub_000000014033E810(Object_14033E810* a0) { return (unsigned char)dbg_14033E810::sub_000000014033E810((dbg_14033E810::Object_14033E810*)a0); }
static __forceinline void* sub_000000014033E9E0(void* a0, int a1) { return (void*)dbg_14033E9E0::sub_000000014033E9E0((dbg_14033E9E0::Object_14033E990*)a0, a1); }
static __forceinline bool sub_000000014033EB80(void* a0, void* a1) { return dbg_14033EB80::sub_000000014033EB80((dbg_14033EB80::Object_14033EB80*)a0, (void*)a1); }
static __forceinline void* sub_000000014033EE30(void* a0) { return (void*)dbg_14033EE30::sub_000000014033EE30((void*)a0); }
void sub_000000014033EEA0(void*);
static __forceinline void sub_000000014033F6B0(void* a0, void* a1, int a2) { dbg_14033F6B0::sub_000000014033F6B0((dbg_14033F6B0::Object_14033F6B0*)a0, (void*)a1, a2); }

static __forceinline void sub_000000014033E190(Object_14033E190* pArg1, void* pArg2)
{
    if (pArg1->p48 && sub_000000014033E810(pArg1->p48->p1000))
    {
        pArg1->p48 = pArg1->p48->p1000;
        sub_000000014033EEA0(pArg1->p48);
    }
    else
    {
        if (!pArg1->p80 || pArg1->n60 == pArg1->n68)
            sub_000000014033EB80(pArg1, (void*)pArg1->n60);
        Object_14033E810* pLocal1 = (Object_14033E810*)sub_000000014033EE30(pArg1->p50);
        sub_000000014033EEA0(pLocal1);
        if (!pArg1->p48)
            pLocal1->p1000 = pLocal1;
        else
        {
            pLocal1->p1000 = pArg1->p48->p1000;
            pArg1->p48->p1000 = pLocal1;
        }
        pArg1->p48 = pLocal1;
        ++pArg1->n60;
    }
    void* pLocal2 = &pArg1->n58;
    long long nLocal3 = ((Object_14033E190_1*)sub_000000014033E9E0(pLocal2, 0))->n10;
    long long nLocal4 = pArg1->n70 * 16;
    Object_14033E190_2* pLocal5 = (Object_14033E190_2*)(nLocal3 + nLocal4);
    pLocal5->p00 = pArg2;
    pLocal5->p08 = pArg1->p48;
    void* pLocal6 = &pArg1->n58;
    void* pLocal7 = &((Object_14033E190_3*)sub_000000014033E9E0(pLocal6, 0))->n08;
    long long nLocal8 = pArg1->n70;
    sub_000000014033F6B0(pLocal7, (void*)nLocal8, 3);
    pArg1->n70 = pArg1->n70 + 1 & pArg1->n68 - 1;
}

}
namespace dbg_14033E0D0 {
struct Object_14033ACC0;
struct Object_14033E0D0;
struct Object_14033E0D0
{
    char _unk0x00[0x28];
    unsigned char n28;                      // 0x28
    char _unk0x29[0x1F];
    Object_14033ACC0* p48;                  // 0x48
};

static __forceinline void* sub_000000014033ACC0(Object_14033ACC0* a0, void* a1) { return (void*)dbg_14033ACC0::sub_000000014033ACC0((dbg_14033ACC0::Object_14033ACC0*)a0, (void*)a1); }
static __forceinline int sub_000000014033DF60(unsigned char a0) { return dbg_14033DF60::sub_000000014033DF60((unsigned char)a0); }
static __forceinline void sub_000000014033E190(void* a0, void* a1) { dbg_14033E190::sub_000000014033E190((dbg_14033E190::Object_14033E190*)a0, (void*)a1); }
static __forceinline void* sub_000000014033EA30(void* a0, int a1) { return (void*)dbg_14033EA30::sub_000000014033EA30((dbg_14033EA30::Object_14033E990*)a0, a1); }

static __forceinline void* sub_000000014033E0D0(Object_14033E0D0* pArg1, long long* pArg2)
{
    void* pLocal1 = &pArg1->n28;
    *pArg2 = (long long)sub_000000014033EA30(pLocal1, 0);
    if ((unsigned char)sub_000000014033DF60(!(*pArg2 & 0x7F) ? true : false))
        sub_000000014033E190(pArg1, (void*)*pArg2);
    Object_14033ACC0* pLocal2 = pArg1->p48;
    return sub_000000014033ACC0(pLocal2, (void*)*pArg2);
}

}
namespace dbg_14033A3B0 {
struct D2Record140F0C810Strc;
struct Object_14033BD10;
struct Object_14033C620;
struct Object_14033E0D0;
struct ProfilerBuffer;
struct ProfilerContext;
struct Object_14033A3B0;
struct Object_14033A3B0_1;
struct Object_14033A3B0
{
    unsigned char n00;                  // 0x00
    char _unk0x01[0x7];
    void* p08;                          // 0x08
};
struct Object_14033A3B0_1
{
    unsigned char n00;                  // 0x00
    unsigned char n01;                  // 0x01
    char _unk0x02[0x7];
    unsigned char n09;                  // 0x09
};

static __forceinline void* sub_0000000140338050(void* a0, unsigned char a1) { return (void*)dbg_140338050::sub_0000000140338050((void*)a0, (unsigned char)a1); }
static __forceinline void* sub_0000000140338080(void* a0, void* a1) { return (void*)dbg_140338080::sub_0000000140338080((void*)a0, (void*)a1); }
static __forceinline void* sub_00000001403380C0(void* a0, void* a1) { return (void*)dbg_1403380C0::sub_00000001403380C0((void*)a0, (void*)a1); }
static __forceinline void* sub_000000014033BD10(Object_14033BD10* a0) { return (void*)dbg_14033BD10::sub_000000014033BD10((dbg_14033BD10::Object_14033BD10*)a0); }
static __forceinline void* sub_000000014033C580() { return (void*)(unsigned long long)dbg_14033C580::sub_000000014033C580(); }
static __forceinline bool sub_000000014033C620(Object_14033C620* a0) { return dbg_14033C620::sub_000000014033C620((dbg_14033C620::Object_14033C620*)a0); }
static __forceinline void* sub_000000014033E0D0(Object_14033E0D0* a0, long long* a1) { return (void*)dbg_14033E0D0::sub_000000014033E0D0((dbg_14033E0D0::Object_14033E0D0*)a0, (long long*)a1); }
void** sub_000000014033E5F0(D2Record140F0C810Strc*);
static __forceinline void sub_000000014033F6B0(void* a0, void* a1, int a2) { dbg_14033F6B0::sub_000000014033F6B0((dbg_14033F6B0::Object_14033F6B0*)a0, (void*)a1, a2); }
ProfilerBuffer* sub_00000001439DAAC0();
ProfilerContext* sub_00000001439DAAE0();

namespace tracy {
static __forceinline void* ZoneScoped(Object_14033A3B0* pArg1, void* pArg2, unsigned char nArg3)
{
    pArg1->n00 = nArg3 && sub_000000014033C620((Object_14033C620*)sub_00000001439DAAE0()) ? true : false;
    if (!pArg1->n00)
    {
    }
    else
    {
        pArg1->p08 = sub_000000014033BD10((Object_14033BD10*)sub_00000001439DAAE0());
        void* pLocal1 = sub_00000001439DAAC0();
        void* pLocal2 = sub_000000014033E5F0((D2Record140F0C810Strc*)pLocal1);
        long long nLocal4;
        Object_14033A3B0_1* pLocal3 = (Object_14033A3B0_1*)sub_000000014033E0D0((Object_14033E0D0*)pLocal1, &nLocal4);
        sub_0000000140338050(&pLocal3->n00, 13);
        sub_0000000140338080(&pLocal3->n01, sub_000000014033C580());
        sub_00000001403380C0(&pLocal3->n09, pArg2);
        sub_000000014033F6B0(pLocal2, (void*)(nLocal4 + 1), 3);
    }
    return pArg1;
}
}

}
namespace dbg_14158E890 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT_TEXT_MESSAGE(expr, text, message) ((void)0)
#define BC_ASSERT_TEXT_MESSAGE_sub_0000000141596430(expr, text, message) ((void)0)
#define BC_ASSERT(...) ((void)0)
bool sub_0000000140727450(D2AssertSite*, const char*, ...);

bool sub_0000000141596430(D2AssertSite*, const char*, ...);

struct D2AssertSite;
struct Object_14033A3B0;
struct Object_14158E890;
struct alignas(8) Object_14158E890_1;
struct Object_14158E890_2;
struct Object_14158E890
{
    void* _unk0x00[2];
};
struct alignas(8) Object_14158E890_1
{
    void* _unk0x00[17];
};
struct Object_14158E890_2
{
    char _unk0x00[0x88];
    unsigned char n88;                  // 0x88
};
struct Interface_14158E890
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(Object_14158E890_1);
};
struct Interface_14158E890_1
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(Object_14158E890_1);
};
struct Interface_14158E890_2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

extern char g_0000000145F9CA20[];
extern void* g_0000000145F9EFF8;
extern unsigned char g_0000000149A104D9;
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
static __forceinline void* ZoneScoped(Object_14033A3B0* a0, void* a1, unsigned char a2) { return (void*)dbg_14033A3B0::tracy::ZoneScoped((dbg_14033A3B0::Object_14033A3B0*)a0, (void*)a1, (unsigned char)a2); }
void sub_0000000140F67DA0(void*);   // 0x0000000140F67DA0
// iblis: differs the debug build's source gives it this prototype
void* sub_00000001405F6130(char const*);   // 0x00000001405F6130
static __forceinline void* Call_sub_00000001405F6130(void* a0) { return (void*)sub_00000001405F6130((char const*)a0); }

namespace UISystem { void Broadcast(Object_14158E890_2* pArg1); }
static __forceinline void UISystem::Broadcast(Object_14158E890_2* pArg1)
{
    Object_14158E890 tLocal1;
    ZoneScoped((Object_14033A3B0*)(&tLocal1), g_0000000145F9CA20, 1);
    if (g_0000000149A104D9 && (*(void**)&g_0000000141E076A8))
    {
        void* pLocal2 = Call_sub_00000001405F6130(g_0000000145F9EFF8);
        void* messageName = ((Interface_14158E890*)pLocal2)->vf6(Object_14158E890_1(*(Object_14158E890_1*)pArg1));
        BC_ASSERT_TEXT_MESSAGE(messageName, "messageName != nullptr", "Unknown message channel.");
        if (messageName)
        {
            void* pLocal4 = Call_sub_00000001405F6130(messageName);
            BC_ASSERT_TEXT_MESSAGE_sub_0000000141596430(((Interface_14158E890_1*)pLocal4)->vf6(Object_14158E890_1(*(Object_14158E890_1*)(&pArg1->n88))), "TypeDesc::GetTypeDesc(messageName)->GetHashName(message.event) != nullptr", "Unknown message.");
        }
        ((Interface_14158E890_2*)(*(void**)&g_0000000141E076A8))->vf4(pArg1);
    }
    sub_0000000140F67DA0(&tLocal1);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT_TEXT_MESSAGE
#undef BC_ASSERT_TEXT_MESSAGE_sub_0000000141596430
#undef BC_ASSERT
}
struct Object_1404BAA00;
struct Object_1404BAA00_1;
struct Object_1404BAA00_2;
struct Object_1404BAA00_3;
struct Object_1404BAA00
{
    char _unk0x00[0x4];
    int n04;                            // 0x04
    unsigned short a08[8];
    long long a18[1];
};
struct Object_1404BAA00_1
{
    int n00;                            // 0x00
};
struct Object_1404BAA00_2
{
    int n00;                            // 0x00
};
struct Object_1404BAA00_3
{
    int n00;                            // 0x00
};

struct Class_1404C8A50
{
    __forceinline void* operator[](void* a0) { return (void*)&((dbg_1404C8A50::Vector_1403571F0*)this)->operator[]((unsigned long long)(unsigned long long)a0); }
    void* _unk0x00[1];
};
extern void* g_0000000141D25618;   // 0x0000000141D25618
bool sub_0000000140145E40(unsigned char nMode);   // 0x0000000140145E40
unsigned char sub_00000001401455D0(unsigned char);   // 0x00000001401455D0

// 0x00000001401475E0
bool NPCMENU_ToggleNpcHandler(int nArg1, int nArg2)
{
    if (sub_000000014036B040())
    {
        return false;
    }
    int nLocal1;
    int nLocal2;
    if (nArg2)
    {
        nLocal1 = 0;
        for (; nLocal1 < ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04; ++nLocal1)
        {
            if ((void*)((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal1] == (void*)sub_00000001401455D0)
            {
                return true;
            }
        }
        nLocal1 = 0;
        for (; nLocal1 < ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04; ++nLocal1)
        {
            if ((void*)((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal1] == (void*)sub_0000000140145E40)
            {
                nLocal2 = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04 - 1;
                for (; nLocal2 >= nLocal1; --nLocal2)
                {
                    ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2 + 1] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2];
                    ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2 + 1] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2];
                }
                Object_1404BAA00_1* pLocal3 = (Object_1404BAA00_1*)(&((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04);
                ++pLocal3->n00;
                ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal1] = (long long)sub_00000001401455D0;
                ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal1] = 0x1507;
                return true;
            }
        }
        nLocal1 = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04 - 1;
        nLocal2 = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04 - 1;
        for (; nLocal2 >= nLocal1; --nLocal2)
        {
            ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2 + 1] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2];
            ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2 + 1] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2];
        }
        Object_1404BAA00_2* pLocal4 = (Object_1404BAA00_2*)(&((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04);
        ++pLocal4->n00;
        ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal1] = (long long)sub_00000001401455D0;
        ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal1] = 0x1507;
        return true;
    }
    else
    {
        nLocal1 = 0;
        for (; nLocal1 < ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04; ++nLocal1)
        {
            if ((void*)((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal1] == (void*)sub_00000001401455D0)
            {
                nLocal2 = nLocal1;
                for (; nLocal2 < ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04 - 1; ++nLocal2)
                {
                    ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a18[nLocal2 + 1];
                    ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2] = ((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->a08[nLocal2 + 1];
                }
                Object_1404BAA00_3* pLocal5 = (Object_1404BAA00_3*)(&((Object_1404BAA00*)((Class_1404C8A50*)((char*)&g_0000000141D25618))->operator[]((void*)(long long)nArg1))->n04);
                --pLocal5->n00;
                break;
            }
        }
        return true;
    }
    return true;
}
