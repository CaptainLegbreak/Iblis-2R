// The Debug build's source for this function (Iblis-2R-Debug 0x1406058F0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "intrin.h"
#include "D2Assert.h"
struct D2AssertSite;
namespace dbg_140340C30 {
static __forceinline int sub_0000000140340C30(int* pArg1)
{
    return *pArg1 < 0 ? -1 : 1;
}

}
namespace dbg_1403823D0 {
static __forceinline int sub_00000001403823D0(void* pArg1)
{
    return 1;
}

}
namespace dbg_140382210 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000140340C30(int* a0) { return dbg_140340C30::sub_0000000140340C30((int*)a0); }
static __forceinline int sub_00000001403823D0(void* a0) { return dbg_1403823D0::sub_00000001403823D0((void*)a0); }

static __forceinline int sub_0000000140382210(void* pArg1)
{
    int nLocal1 = (int)pArg1;
    BC_ASSERT_TEXT((long long)nLocal1 == (long long)pArg1 && sub_0000000140340C30(&nLocal1) == sub_00000001403823D0(&pArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140388CA0 {
static __forceinline int sub_0000000140388CA0(unsigned char nValue)
{
    return nValue;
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
namespace dbg_1437789F0 {
unsigned long long sub_0000000140B4BB80(char*, unsigned long long, char const*);   // 0x0000000140B4BB80
static __forceinline void* Call_sub_0000000140B4BB80(void* a0, void* a1, void* a2) { return (void*)(unsigned long long)sub_0000000140B4BB80((char*)a0, (unsigned long long)(unsigned long long)a1, (char const*)a2); }
void sub_0000000143779720(void*, void*, void*);
void* sub_000000014377E5F0(void*, void*, void*, void*);
void* sub_000000014377EB50(void*, void*, void*, void*, void*);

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
    return Call_sub_0000000140B4BB80((void*)dst, (void*)dstLen, (void*)")");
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

char const* sub_0000000140B4BAA0(char const*, char const*);   // 0x0000000140B4BAA0
static __forceinline void* Call_sub_0000000140B4BAA0(void* a0, void* a1, void* a2) { return (void*)sub_0000000140B4BAA0((char const*)a0, (char const*)a1); }

namespace bcDebugArgs { void Append(Object_14377EC80* pArg1, void* str); }

static __forceinline void bcDebugArgs::Append(Object_14377EC80* pArg1, void* str)
{
    if (pArg1->n10 < pArg1->n08)
    {
        long long nLocal1 = (long long)Call_sub_0000000140B4BAA0((void*)(pArg1->n00 + pArg1->n10), (void*)(pArg1->n08 - pArg1->n10), str);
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

char const* sub_0000000140B4BAA0(char const*, char const*);   // 0x0000000140B4BAA0
static __forceinline void* Call_sub_0000000140B4BAA0(void* a0, void* a1, void* a2) { return (void*)sub_0000000140B4BAA0((char const*)a0, (char const*)a1); }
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
        Call_sub_0000000140B4BAA0((void*)(pArg1->n00 + (long long)pArg1->p10), (void*)(pArg1->n08 - (long long)pArg1->p10), (void*)"...");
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
namespace dbg_140949B90 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline bool sub_0000000140334FE0(D2AssertSite* a0, const unsigned long long& a1, const unsigned long long& a2) { dbg_140334FE0::sub_0000000140334FE0((dbg_140334FE0::D2DetailedAssertSite*)a0, (void*)&a1, (void*)&a2); return (bool)0; }

struct Element_140949B90
{
    char aData[0x10];
};
struct Array_140949B90
{
    Element_140949B90 m_data[4];
    Element_140949B90& operator[](unsigned long long n);
};

__forceinline Element_140949B90& Array_140949B90::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < 4, "n < N", "n", sub_0000000140334FE0, n, 4);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140959A50 {
static __forceinline long long sub_0000000140959A50(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140924590 {
struct D2DataTablesStrc;

extern char g_0000000141D259E0[];   // 0x0000000141D259E0
// iblis: differs the debug build's source gives it this type
static __forceinline bool sub_0000000140388CA0(unsigned char a0) { return (bool)dbg_140388CA0::sub_0000000140388CA0((unsigned char)a0); }
static __forceinline void* sub_0000000140949B90(void* a0, void* a1) { return (void*)&((dbg_140949B90::Array_140949B90*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }
static __forceinline void* sub_0000000140959A50(void* a0) { return (void*)(unsigned long long)dbg_140959A50::sub_0000000140959A50((char*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    sub_0000000140388CA0(nArg1) >= sub_0000000140388CA0(1) && sub_0000000140388CA0(nArg1) <= sub_0000000140388CA0(3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return (D2DataTablesStrc const*)sub_0000000140959A50(sub_0000000140949B90(g_0000000141D259E0, (void*)(unsigned long long)(unsigned int)sub_0000000140388CA0(nArg1)));
}
#undef _wassert
}
namespace dbg_140AE5DC0 {
static __forceinline long long sub_0000000140AE5DC0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140ADF5A0 {
struct D2DataTablesStrc;
struct Object_140ADF5A0;
struct Object_140ADF5A0
{
    char _unk0x00[0x4E0];
    unsigned char n4E0;                     // 0x4E0
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140AE5DC0(void* a0) { return (void*)(unsigned long long)dbg_140AE5DC0::sub_0000000140AE5DC0((char*)a0); }

static __forceinline int sub_0000000140ADF5A0()
{
    Object_140ADF5A0* pLocal1 = (Object_140ADF5A0*)DATATBLS_GetDataTables(3);
    return sub_0000000140382210(sub_0000000140AE5DC0(&pLocal1->n4E0));
}

}
namespace dbg_140AE3E00 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline bool sub_0000000140334FE0(D2AssertSite* a0, const unsigned long long& a1, const unsigned long long& a2) { dbg_140334FE0::sub_0000000140334FE0((dbg_140334FE0::D2DetailedAssertSite*)a0, (void*)&a1, (void*)&a2); return (bool)0; }

struct Element_140AE3E00
{
    char aData[0x138];
};
struct Vector_140AE3E00
{
    Element_140AE3E00* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_140AE3E00& operator[](unsigned long long n);
};

__forceinline Element_140AE3E00& Vector_140AE3E00::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140AE0B60 {
struct D2DataTablesStrc;
struct Object_140AE0B60;
struct Object_140AE0B60
{
    char _unk0x00[0x4E0];
    unsigned char n4E0;                 // 0x4E0
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline int sub_0000000140ADF5A0() { return dbg_140ADF5A0::sub_0000000140ADF5A0(); }
static __forceinline void* sub_0000000140AE3E00(void* a0, void* a1) { return (void*)&((dbg_140AE3E00::Vector_140AE3E00*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }

static __forceinline void* sub_0000000140AE0B60(int nArg1)
{
    Object_140AE0B60* pLocal1 = (Object_140AE0B60*)DATATBLS_GetDataTables(3);
    if (nArg1 >= 0 && nArg1 < sub_0000000140ADF5A0())
    {
        void* pLocal2 = &pLocal1->n4E0;
        return sub_0000000140AE3E00(pLocal2, (void*)(long long)nArg1);
    }
    return 0;
}

}
namespace dbg_140421DC0 {
struct Object_140421DC0;
#pragma pack(push, 1)
struct Object_140421DC0
{
    char _unk0x00[0xBB];
    int nBB;                                // 0xBB
};
#pragma pack(pop)

extern bool g_0000000141C79046;   // 0x0000000141C79046
static __forceinline int sub_0000000140ADF5A0() { return dbg_140ADF5A0::sub_0000000140ADF5A0(); }
static __forceinline void* sub_0000000140AE0B60(int a0) { return (void*)dbg_140AE0B60::sub_0000000140AE0B60(a0); }
#define _wassert(...) ((void)0)

static __forceinline void* sub_0000000140421DC0(int nArg1, void* pArg2, int nArg3)
{
    if (pArg2)
        *(unsigned char*)pArg2 = 0;
    if (!sub_0000000140ADF5A0())
        return nullptr;
    (void)(nArg1 >= 0 && nArg1 < sub_0000000140ADF5A0() || (_wassert((wchar_t const*)L"eSound >= ESOUND_NONE && eSound < SoundGetNumSounds()", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Sound\\SoundHdr.cpp", 227), 0));
    if (nArg1 < 0 || nArg1 >= sub_0000000140ADF5A0())
        return nullptr;
    Object_140421DC0* pLocal1 = (Object_140421DC0*)sub_0000000140AE0B60(nArg1);
    if (nArg3 == 1 || !(*(unsigned char*)&g_0000000141C79046) && nArg3 != 2)
        return pLocal1;
    if (pLocal1->nBB > 0 && pLocal1->nBB < sub_0000000140ADF5A0())
    {
        if (pArg2)
            *(unsigned char*)pArg2 = 1;
        return sub_0000000140AE0B60(pLocal1->nBB);
    }
    return pLocal1;
}
#undef _wassert
}
struct Object_1406058F0;
struct Object_1406058F0_1;
#pragma pack(push, 1)
struct Object_1406058F0_1
{
    char _unk0x00[0x4];
    int n04;                                // 0x04
    char _unk0x08[0x4];
    void* p0C;                              // 0x0C
    char _unk0x14[0x28];
    int n3C;                                // 0x3C
    char _unk0x40[0xA];
    int n4A;                                // 0x4A
};
#pragma pack(pop)
struct Object_1406058F0
{
    char _unk0x00[0x98];
    unsigned char n98;                      // 0x98
};

static __forceinline void* sub_0000000140421DC0(int a0, void* a1, int a2) { return (void*)dbg_140421DC0::sub_0000000140421DC0(a0, (void*)a1, a2); }
void sub_00000001400F0710(void*, int, int, int);   // 0x00000001400F0710
static __forceinline void Call_sub_00000001400F0710(void* a0, int a1, int a2, unsigned int a3) { sub_00000001400F0710((void*)a0, a1, a2, (int)a3); }

// 0x00000001400EE210
void SOUNDHDR_GetSoundRecord(Object_1406058F0_1* pArg1)
{
    Object_1406058F0* pLocal1 = (Object_1406058F0*)sub_0000000140421DC0(pArg1->n04, nullptr, 0);
    pArg1->n4A = 1;
    if (pLocal1->n98 && pArg1->n3C == 1)
        Call_sub_00000001400F0710(pArg1->p0C, 0, 0, pLocal1->n98);
}
