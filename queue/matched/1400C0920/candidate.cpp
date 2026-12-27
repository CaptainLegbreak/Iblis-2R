// The Debug build's source for this function (Iblis-2R-Debug 0x14051F6E0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "intrin.h"
struct D2AssertSite;
namespace dbg_14051EDB0 {
struct Object_140523090;
struct Object_14051EDB0;
struct Object_14051EDB0
{
    char _unk0x00[0xD20];
    unsigned char n1948;                // 0x1948
};

unsigned char sub_00000001400C3270(Object_140523090*, int, int, unsigned char);   // 0x00000001400C3270
// iblis: differs the debug build's source gives it this prototype

static __forceinline void sub_000000014051EDB0(Object_14051EDB0* pArg1, int nArg2, int nArg3, unsigned char nArg4)
{
    if (pArg1->n1948 && nArg3 != -1)
    {
        sub_00000001400C3270((Object_140523090*)pArg1, nArg2, nArg3, nArg4);
    }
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
namespace dbg_14052AA80 {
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

static __forceinline void sub_000000014052AA80(Object_14034D690* pArg1, void* pArg2)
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
namespace dbg_140529DD0 {
struct Object_143777E80;
struct Object_14034D040;
struct Object_14034D040
{
    void* p00;                          // 0x00
    unsigned long long n08;             // 0x08
};

static __forceinline void sub_000000014052AA80(void* a0, void* a1) { dbg_14052AA80::sub_000000014052AA80((dbg_14052AA80::Object_14034D690*)a0, (void*)a1); }
namespace bcDebugArgs {
static __forceinline void Truncate(Object_143777E80* a0) { dbg_143777E80::bcDebugArgs::Truncate((dbg_143777E80::Object_143777E80*)a0); }
}

static __forceinline void* sub_0000000140529DD0(Object_14034D040* pArg1, void* pArg2)
{
    if (pArg1->n08 > 0 && !(char)((unsigned char*)pArg1->p00)[0])
    {
        sub_000000014052AA80(pArg1, pArg2);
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
namespace dbg_140529E40 {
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
static __forceinline void* sub_0000000140529DD0(void* a0, void* a1) { return (void*)dbg_140529DD0::sub_0000000140529DD0((dbg_140529DD0::Object_14034D040*)a0, (void*)a1); }
static __forceinline bool _bcCallHandleError(D2DetailedAssertSite* a0, D2AssertArgsStrc const* a1) { return dbg_143780BC0::_bcCallHandleError((void*)a0, (void*)a1); }

static __forceinline void D2_ReportAssertMessage(D2DetailedAssertSite* pArg1, void* pArg2)
{
    Object_140366150 tLocal1;
    Object_140366150_1 tLocal2;
    void* pLocal3 = sub_0000000140335480(&tLocal2, &tLocal1, (void*)0x1000, pArg1->p10);
    void* pLocal4 = sub_0000000140529DD0(pLocal3, pArg2);
    _bcCallHandleError(pArg1, (D2AssertArgsStrc const*)(&pLocal4));
}

}
namespace dbg_140520760 {
static __forceinline bool sub_0000000140520760(int* pArg1)
{
    return *pArg1 == -1;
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
namespace dbg_14377B960 {
unsigned long long sub_0000000140AC9A80(char*, unsigned long long, char const*);   // 0x0000000140AC9A80
static __forceinline void* Call_sub_0000000140AC9A80(void* a0, void* a1, void* a2) { return (void*)(unsigned long long)sub_0000000140AC9A80((char*)a0, (unsigned long long)(unsigned long long)a1, (char const*)a2); }
void* sub_000000014377DA80(long long, long long, void**);

static __forceinline void* sub_000000014377B960(void* dst, void* len, void* pArg3, void* pArg4)
{
    unsigned long long length = (unsigned long long)Call_sub_0000000140AC9A80(dst, len, pArg3);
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
namespace dbg_14377DB40 {
struct Object_14358B120;
struct Object_14358B120
{
    void* p00;                          // 0x00
};

void* sub_000000014072C380(void*, void*, void*);
void* sub_000000014377B8A0(void*, void*, void*, void*);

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
namespace dbg_140531B00 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline bool sub_0000000140334FE0(D2AssertSite* a0, const unsigned long long& a1, const unsigned long long& a2) { dbg_140334FE0::sub_0000000140334FE0((dbg_140334FE0::D2DetailedAssertSite*)a0, (void*)&a1, (void*)&a2); return (bool)0; }

struct Element_140531B00
{
    char aData[0x14];
};
struct Array_140531B00
{
    Element_140531B00 m_data[2];
    Element_140531B00& operator[](unsigned long long n);
};

__forceinline Element_140531B00& Array_140531B00::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < 2, "n < N", "n", sub_0000000140334FE0, n, 2);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140521260 {
#define BC_ASSERT_MESSAGE(expr, message) ((void)0)
#define BC_ASSERT(...) ((void)0)
bool sub_0000000140529E40(D2AssertSite*, const char*, ...);

struct Object_140521260;
struct Object_140521260
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline bool sub_0000000140520760(int* a0) { return dbg_140520760::sub_0000000140520760((int*)a0); }
static __forceinline void* sub_0000000140531B00(void* a0, void* a1) { return (void*)&((dbg_140531B00::Array_140531B00*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }

static __forceinline int sub_0000000140521260(void* pArg1, int index)
{
    BC_ASSERT_MESSAGE(index == 0 || index == 1, "The button queue only has two indices and a value outside of that range was passed in.");
    int nLocal1 = -1;
    void* pLocal2 = pArg1;
    void* pLocal3;
    if (((Object_140521260*)sub_0000000140531B00(pLocal2, (void*)(long long)index))->n08 && !sub_0000000140520760((int*)(pLocal3 = pArg1, sub_0000000140531B00(pLocal3, (void*)(long long)index))))
    {
        void* pLocal4 = pArg1;
        nLocal1 = *(int*)sub_0000000140531B00(pLocal4, (void*)(long long)index);
    }
    return nLocal1;
}
#undef BC_ASSERT_MESSAGE
#undef BC_ASSERT
}
namespace dbg_1405319C0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline bool sub_0000000140334FE0(D2AssertSite* a0, const unsigned long long& a1, const unsigned long long& a2) { dbg_140334FE0::sub_0000000140334FE0((dbg_140334FE0::D2DetailedAssertSite*)a0, (void*)&a1, (void*)&a2); return (bool)0; }

struct Element_1405319C0
{
    char aData[0xB8];
};
struct Array_1405319C0
{
    Element_1405319C0 m_data[8];
    Element_1405319C0& operator[](unsigned long long n);
};

__forceinline Element_1405319C0& Array_1405319C0::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < 8, "n < N", "n", sub_0000000140334FE0, n, 8);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140535AB0 {
static __forceinline int sub_0000000140535AB0(void* pArg1)
{
    return 8;
}

}
struct Object_14051F6E0;
struct Object_14051F6E0_1;
struct Object_14051F6E0_1
{
    char _unk0x00[0x8C];
    unsigned char n8C;                      // 0x8C
};
struct Object_14051F6E0
{
    char _unk0x00[0xD28];
    unsigned char n1950;                    // 0x1950
};

static __forceinline void sub_000000014051EDB0(void* a0, int a1, int a2, unsigned char a3) { dbg_14051EDB0::sub_000000014051EDB0((dbg_14051EDB0::Object_14051EDB0*)a0, a1, a2, (unsigned char)a3); }
static __forceinline int sub_0000000140521260(void* a0, int a1) { return dbg_140521260::sub_0000000140521260((void*)a0, a1); }
static __forceinline void* sub_00000001405319C0(void* a0, void* a1) { return (void*)&((dbg_1405319C0::Array_1405319C0*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }
static __forceinline void* sub_0000000140535AB0(void* a0) { return (void*)(unsigned long long)dbg_140535AB0::sub_0000000140535AB0((void*)a0); }

// 0x00000001400C0920
void sub_00000001400C0920(void* pArg1)
{
    for (int nLocal1 = 0; (unsigned long long)(long long)nLocal1 < (unsigned long long)sub_0000000140535AB0(&((Object_14051F6E0*)pArg1)->n1950); ++nLocal1)
    {
        void* pLocal2 = &((Object_14051F6E0*)pArg1)->n1950;
        Object_14051F6E0_1* pLocal3 = (Object_14051F6E0_1*)sub_00000001405319C0(pLocal2, (void*)(long long)nLocal1);
        void* pLocal4 = &pLocal3->n8C;
        int nLocal5 = sub_0000000140521260(pLocal4, 0);
        if (nLocal5 != -1)
            sub_000000014051EDB0(pArg1, nLocal1, nLocal5, 0);
        void* pLocal6 = &pLocal3->n8C;
        nLocal5 = sub_0000000140521260(pLocal6, 1);
        if (nLocal5 != -1)
            sub_000000014051EDB0(pArg1, nLocal1, nLocal5, 0);
    }
}
