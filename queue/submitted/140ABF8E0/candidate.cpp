// iblis: std:c++17
// The Debug build's source for this function (Iblis-2R-Debug 0x143556BF0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "intrin.h"
namespace dbg_143533950 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum class Byte : unsigned char {};

extern char const* g_0000000141C2D480[];   // 0x0000000141C2D480

static __forceinline void* tactResultString(unsigned char nArg1)
{
    BC_ASSERT_TEXT(Byte(nArg1) < Byte(19), "result < tactResult::_Count");
    return ((void**)g_0000000141C2D480)[(unsigned long long)(unsigned int)nArg1];
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140343B80 {
struct Object_14121A0E0;
struct Object_14121A0E0
{
    int n00;                            // 0x00
};

static __forceinline int sub_0000000140343B80(void* pArg1, Object_14121A0E0* pArg2, int nArg3)
{
    int nLocal1 = 0;
    nLocal1 -= pArg2->n00;
    int nLocal2 = nLocal1;
    int nLocal3 = _InterlockedExchangeAdd((volatile long*)pArg1, nLocal2);
    int nLocal4 = nLocal3;
    return nLocal4;
}

}
namespace dbg_140343AD0 {
static __forceinline int sub_0000000140343B80(void* a0, void* a1, int a2) { return dbg_140343B80::sub_0000000140343B80((void*)a0, (dbg_140343B80::Object_14121A0E0*)a1, a2); }

static __forceinline int sub_0000000140343AD0(void* pArg1, int nArg2)
{
    int nLocal1 = 1;
    return sub_0000000140343B80(pArg1, &nLocal1, nArg2) - 1;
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
namespace dbg_141A0DF10 {
#define BC_ASSERT(...) ((void)0)
struct Object_141A0DF10;
struct Object_141A0DF10
{
    virtual void Slot0();
    virtual void Slot1();
    unsigned char n08;                      // 0x08
};

static __forceinline int sub_0000000140343AD0(void* a0, int a1) { return dbg_140343AD0::sub_0000000140343AD0((void*)a0, a1); }
static __forceinline void bcAtomicThreadFence(int a0) { dbg_141A0DEF0::bcAtomicThreadFence(a0); }

static __forceinline void sub_0000000141A0DF10(Object_141A0DF10* p)
{
    int newCount = sub_0000000140343AD0(&p->n08, 3);
    BC_ASSERT(newCount >= 0);
    if (newCount == 0)
    {
        bcAtomicThreadFence(2);
        p->Slot1();
    }
}
#undef BC_ASSERT
}
namespace dbg_143539280 {
static __forceinline void sub_0000000141A0DF10(void* a0) { dbg_141A0DF10::sub_0000000141A0DF10((dbg_141A0DF10::Object_141A0DF10*)a0); }

static __forceinline void sub_0000000143539280(void** ppData)
{
    if (*ppData)
    {
        sub_0000000141A0DF10(*ppData);
    }
}

}
namespace dbg_143539370 {
static __forceinline long long sub_0000000143539370(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_143534490 {
namespace cas {
long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140B4BD10
}

static __forceinline void sub_0000000143534490(void* p0, void* p1, void* p2)
{
    cas::sub_0000000140B4BD10((char*)p0, (unsigned long long)p1, (const unsigned char*)p2, 16);
}

}
namespace dbg_143533E00 {
struct Object_143533B50;
struct Object_143533B50
{
    unsigned char n00;                      // 0x00
};

static __forceinline void* sub_0000000143534490(void* a0, void* a1, void* a2) { dbg_143534490::sub_0000000143534490((void*)a0, (void*)a1, (void*)a2); return (void*)0; }

static __forceinline void* sub_0000000143533E00(void* pArg1, void* pArg2, Object_143533B50* pArg3)
{
    return sub_0000000143534490(pArg1, pArg2, &pArg3->n00);
}

}
namespace dbg_14354D430 {
static __forceinline void* sub_0000000143533E00(void* a0, void* a1, void* a2) { return (void*)dbg_143533E00::sub_0000000143533E00((void*)a0, (void*)a1, (dbg_143533E00::Object_143533B50*)a2); }

static __forceinline void* sub_000000014354D430(void* pArg1, void* pArg2)
{
    return sub_0000000143533E00(pArg1, (void*)33, pArg2);
}

}
namespace dbg_14355C8C0 {
struct Object_140F826C0;
struct Object_140F826C0_1;
struct Object_140F826C0
{
    void* p00;                          // 0x00
};
struct Object_140F826C0_1
{
    void* p00;                          // 0x00
};

static __forceinline void sub_0000000141A0DF10(void* a0) { dbg_141A0DF10::sub_0000000141A0DF10((dbg_141A0DF10::Object_141A0DF10*)a0); }

static __forceinline void* sub_000000014355C8C0(Object_140F826C0* pArg1, Object_140F826C0_1* pArg2)
{
    if (pArg1->p00)
    {
        sub_0000000141A0DF10(pArg1->p00);
    }
    pArg1->p00 = pArg2->p00;
    pArg2->p00 = 0;
    return pArg1;
}

}
namespace dbg_14355F1B0 {
struct D2Record1407BC900Strc
{
    unsigned char pad0x00[0x10];        // 0x00
    void* nField;                       // 0x10
};

static __forceinline void** sub_000000014355F1B0(D2Record1407BC900Strc* pRecord)
{
    return &pRecord->nField;
}

}
namespace dbg_14357D750 {
static __forceinline int sub_000000014357D750(int nArg1)
{
    return nArg1 * 24 + 12;
}

}
namespace dbg_14357EC20 {
struct Object_143559470;
struct Object_143559470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void*);
};

static __forceinline void sub_000000014357EC20(Object_143559470* pArg1, void* pArg2)
{
    pArg1->Slot4(pArg2);
}

}
namespace dbg_140343850 {
static __forceinline void* sub_0000000140343850(unsigned char* pArg1, long long nArg2)
{
    return (void*)((long long)(&pArg1[nArg2 - 1]) & ~(nArg2 - 1));
}

}
namespace dbg_14357EC60 {
struct Object_14357EC60;
struct Object_14357EC60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void*);
};

static __forceinline void* sub_0000000140343850(void* a0, void* a1) { return (void*)dbg_140343850::sub_0000000140343850((unsigned char*)a0, (long long)(unsigned long long)a1); }

static __forceinline void sub_000000014357EC60(Object_14357EC60* pArg1, long long nArg2)
{
    if (nArg2 != 0)
    {
        void* pLocal1 = (void*)4;
        long long nLocal2 = (long long)sub_0000000140343850((void*)8, pLocal1);
        unsigned long long* pLocal3 = (unsigned long long*)(nArg2 - nLocal2);
        unsigned long long nLocal4 = *pLocal3;
        for (unsigned long long nLocal5 = 0; nLocal5 < nLocal4; ++nLocal5)
        {
        }
        pArg1->Slot4(pLocal3);
    }
}

}
namespace dbg_14357DC70 {
struct Object_14357EC60;
struct Object_14357DC70;
struct Object_14357DC70
{
    char _unk0x00[0x10];
    long long n10;                      // 0x10
};

struct Hooks_140AC6E00;
Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0
static __forceinline void* Call_sub_0000000140AB60C0() { return (void*)sub_0000000140AB60C0(); }
static __forceinline void sub_000000014357EC20(void* a0, void* a1) { dbg_14357EC20::sub_000000014357EC20((dbg_14357EC20::Object_143559470*)a0, (void*)a1); }
static __forceinline void sub_000000014357EC60(Object_14357EC60* a0, long long a1) { dbg_14357EC60::sub_000000014357EC60((dbg_14357EC60::Object_14357EC60*)a0, (long long)a1); }

static __forceinline void sub_000000014357DC70(Object_14357DC70* pArg1)
{
    if (!pArg1)
    {
        return;
    }
    if (pArg1->n10)
    {
        sub_000000014357EC60((Object_14357EC60*)Call_sub_0000000140AB60C0(), pArg1->n10);
    }
    sub_000000014357EC20(Call_sub_0000000140AB60C0(), pArg1);
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum class Byte : unsigned char {};
struct Object_143556BF0;
struct Object_143556BF0_1;
struct Object_143556BF0_2;
struct Object_143556BF0_3;
struct Object_143556BF0_4;
struct Object_143556BF0_5;
struct Object_143556BF0_6;
struct Object_143556BF0_6
{
    char _unk0x00[0x4];
    unsigned int n04;                       // 0x04
};
struct Object_143556BF0_5
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    char _unk0x10[0x20];
    unsigned char n30;                      // 0x30
};
struct Object_143556BF0_4
{
    char _unk0x00[0x28];
};
struct Object_143556BF0_3
{
    char _unk0x00[0x18];
    int n18;                                // 0x18
};
struct Object_143556BF0_2
{
    char _unk0x00[0x20];
    Object_143556BF0_3* p20;                // 0x20
};
struct Object_143556BF0_1
{
    char _unk0x00[0x450];
    unsigned char n450;                     // 0x450
    char _unk0x451[0x45F];
    unsigned char n8B0;                     // 0x8B0
};
struct Object_143556BF0
{
    char _unk0x00[0x10];
    Object_143556BF0_1* p10;                // 0x10
    char _unk0x18[0x38];
    unsigned char n50;                      // 0x50
    char _unk0x51[0x17];
    int n68;                                // 0x68
    unsigned char n6C;                      // 0x6C
    char _unk0x6D[0x37];
    int nA4;                                // 0xA4
    int nA8;                                // 0xA8
    char _unk0xAC[0x2C];
    unsigned char nD8;                      // 0xD8
    char _unk0xD9[0x7];
    int nE0;                                // 0xE0
    char _unk0xE4[0x44];
    int n128;                               // 0x128
    char _unk0x12C[0xF0];
    int n21C;                               // 0x21C
};

static __forceinline void* tactResultString(unsigned char a0) { return (void*)dbg_143533950::tactResultString((unsigned char)a0); }
void* sub_0000000140AB5750(void*, void*, void*, void*, void*);   // 0x0000000140AB5750
static __forceinline void sub_0000000143539280(void* a0) { dbg_143539280::sub_0000000143539280((void**)a0); }

static __forceinline void* sub_0000000143539370(void* a0) { return (void*)(unsigned long long)dbg_143539370::sub_0000000143539370((char*)a0); }
static __forceinline void* sub_000000014354D430(void* a0, void* a1) { return (void*)dbg_14354D430::sub_000000014354D430((void*)a0, (void*)a1); }
void sub_0000000140ABF670(void*, void*);   // 0x0000000140ABF670
static __forceinline void* sub_000000014355C8C0(void* a0, void* a1) { return (void*)dbg_14355C8C0::sub_000000014355C8C0((dbg_14355C8C0::Object_140F826C0*)a0, (dbg_14355C8C0::Object_140F826C0_1*)a1); }
static __forceinline void* sub_000000014355F1B0(void* a0) { return (void*)dbg_14355F1B0::sub_000000014355F1B0((dbg_14355F1B0::D2Record1407BC900Strc*)a0); }
static __forceinline int sub_000000014357D750(int a0) { return dbg_14357D750::sub_000000014357D750(a0); }
static __forceinline void sub_000000014357DC70(void* a0) { dbg_14357DC70::sub_000000014357DC70((dbg_14357DC70::Object_14357DC70*)a0); }
struct Owner_140ACD6D0;
unsigned int sub_0000000140ACD6D0(Owner_140ACD6D0*, int const*);   // 0x0000000140ACD6D0
static __forceinline int Call_sub_0000000140ACD6D0(void* a0, void* a1) { return (int)sub_0000000140ACD6D0((Owner_140ACD6D0*)a0, (int const*)a1); }
struct Owner_140ACD790;
void sub_0000000140ACD790(Owner_140ACD790*, unsigned int, int const*);   // 0x0000000140ACD790
static __forceinline void Call_sub_0000000140ACD790(void* a0, int a1, void* a2) { sub_0000000140ACD790((Owner_140ACD790*)a0, (unsigned int)a1, (int const*)a2); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140ABF8E0
void sub_0000000140ABF8E0(Object_143556BF0* pArg1, Object_143556BF0_5* pArg2, unsigned char nArg3, int nArg4, void* pArg5, void** failedSubSpans, int failedSpanCount)
{
    BC_ASSERT_TEXT(Byte(pArg1->n50) == Byte(14), "m_stage == tactAsyncFileReadStage::WaitingForSpanStreamers");
    if (pArg5)
    {
        BC_ASSERT_TEXT(!sub_0000000143539330(&pArg1->nD8), "!m_eHeader");
        unsigned char nLocal1 = pArg1->nA4 == 0 && pArg1->nA8 == pArg1->n68 ? false : true;
        if (nLocal1 || (unsigned int)failedSpanCount > 0)
        {
            void* pLocal2;
            sub_000000014355C8C0(&pArg1->nD8, sub_0000000140AB5750(&pArg1->p10->n8B0, &pLocal2, &pArg1->n6C, pArg5, nullptr));
            sub_0000000143539280(&pLocal2);
            pArg1->nE0 = sub_000000014357D750(((Object_143556BF0_2*)sub_0000000143539370(&pArg1->nD8))->p20->n18);
        }
        else
        {
            sub_000000014357DC70(pArg5);
            pArg5 = nullptr;
        }
    }
    if (Byte(nArg3) == Byte(0))
    {
        BC_ASSERT(!failedSubSpans && failedSpanCount == 0);
        return;
    }
    if (Byte(nArg3) == Byte(11) || Byte(nArg3) == Byte(10) || Byte(nArg3) == Byte(2) || Byte(nArg3) == Byte(13))
        return;
    Object_143556BF0_4 tLocal3;
    sub_000000014354D430(&tLocal3, &pArg1->n6C);
    if (Byte(nArg3) == Byte(17))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\async_state\\async_file_read_state.cpp", 0x54C, (char const*)"Exhausted all hosts trying to download '%s' for read.", &tLocal3);
        return;
    }
    if (0 != 1)
        LogRelease((char const*)"tact", 3, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\async_state\\async_file_read_state.cpp", 0x551, (char const*)"Failed to make data (%u, %u) resident for e-key %s. Server: %u | Error (%u): %s", pArg2->n08, pArg2->n0C, &tLocal3, nArg4, nArg3, tactResultString(nArg3));
    pArg2->n30 = 1;
    if (pArg1->n21C == 0)
        pArg1->n21C = Call_sub_0000000140ACD6D0(sub_000000014355F1B0(&pArg1->p10->n450), &nArg4);
    else
        Call_sub_0000000140ACD790(sub_000000014355F1B0(&pArg1->p10->n450), pArg1->n21C, &nArg4);
    pArg1->n128 += failedSpanCount;
    for (unsigned int nLocal4 = 0; nLocal4 < failedSpanCount; ++nLocal4)
    {
        Object_143556BF0_6* pLocal5 = (Object_143556BF0_6*)(&failedSubSpans[(unsigned long long)nLocal4]);
        BC_ASSERT_TEXT(pLocal5->n04 > 0, "span.size > 0");
        sub_0000000140ABF670(pArg1, pLocal5);
    }
}
