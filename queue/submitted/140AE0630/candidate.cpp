// The Debug build's source for this function (Iblis-2R-Debug 0x1435CF170) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
namespace dbg_140362310 {
static __forceinline bool bcIsStrNullOrEmpty(char* pArg1)
{
    return !pArg1 || !*pArg1;
}

}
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
namespace dbg_14353F280 {
#define BC_ASSERT_HAND(expr, captures, text, message, report, ...) (true)
#define BC_ASSERT_SAY(expr, captures, text, message, ...) (true)
#define BC_ASSERT(...) ((void)0)
#define D2_CAPTURES(...) __VA_ARGS__

struct Object_14353F280;
struct Object_14353F280
{
    long long n00;                      // 0x00
};

struct D2DetailedAssertSite;
struct Object_143543390;
struct Object_143543390
{
    unsigned int n00;                   // 0x00
};

static __forceinline int sub_000000014353F280(Object_14353F280* pArg1)
{
    unsigned int nLocal1 = *(int*)((char*)pArg1 + 0);
    BC_ASSERT_SAY((unsigned long long)nLocal1 == pArg1->n00, (&c0 = *(Object_143543390*)(&nLocal1), &c1 = *(char*)pArg1), "static_cast<U>(dst) == src", "static_cast<U>(dst)", void* pLocal1 = (void*)(unsigned long long)(&c0)->n00; return sub_000000014353CAA0((D2DetailedAssertSite*)&site, &pLocal1, (&c1), (&c0)););
    return nLocal1;
}
#undef BC_ASSERT_HAND
#undef BC_ASSERT_SAY
#undef BC_ASSERT
#undef D2_CAPTURES
}
namespace dbg_1435442B0 {
static __forceinline int sub_000000014353F280(void* a0) { return dbg_14353F280::sub_000000014353F280((dbg_14353F280::Object_14353F280*)a0); }
namespace bcString {
void Assign(void*, void*, unsigned int);   // 0x0000000140B54510
// iblis: differs the debug build's source gives it this prototype
}

static __forceinline void sub_00000001435442B0(void* pArg1, void* pArg2)
{
    void* pLocal1 = (void*)strlen((const char*)pArg2);
    bcString::Assign(pArg1, pArg2, sub_000000014353F280(&pLocal1));
}

}
namespace dbg_143549240 {
#define BC_ASSERT(...) ((void)0)
typedef void (*Fn_143549240)(void*, void*, void*);
struct Object_143549240;
struct Object_143549240
{
    void sub_0000000143549240(unsigned char nArg2);
    char _unk0x00[0x10];
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    Fn_143549240 p20;                       // 0x20
    void* p28;                              // 0x28
    unsigned char n30;                      // 0x30
    unsigned char m_pending;                // 0x31
};

__forceinline void Object_143549240::sub_0000000143549240(unsigned char nArg2)
{
    BC_ASSERT(m_pending);
    this->n30 = nArg2;
    this->m_pending = 0;
    if (this->p20)
        this->p20(this->p28, this->p10, this->p18);
}
#undef BC_ASSERT
}
namespace dbg_1435CF350 {
void* sub_0000000140752F30(unsigned long long);
void sub_0000000140752EC0(void*, unsigned long long);
namespace std {
 [[noreturn]] void _Xlen_string();
}

struct String_140753900
{
    union
    {
        char aBuf[16];
        char* pPtr;
    };                                      // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nRes;                // 0x18

    static unsigned long long MaxSize() { return 0x7FFFFFFFFFFFFFFFull; }

    char* Ptr()
    {
        char* p = aBuf;
        if (nRes >= 16)
            p = pPtr;
        return p;
    }

    unsigned long long CalculateGrowth(unsigned long long nRequested) const
    {
        const unsigned long long nMasked = nRequested | 15;
        const unsigned long long nMax = MaxSize();
        if (nMasked > nMax)
            return nMax;
        const unsigned long long nOld = nRes;
        if (nOld > nMax - nOld / 2)
            return nMax;
        const unsigned long long nGeometric = nOld + nOld / 2;
        if (nMasked < nGeometric)
            return nGeometric;
        return nMasked;
    }

    template <class Fn, class... Args>
    String_140753900& ReallocateGrowBy(unsigned long long nIncrease, Fn fn, Args... args)
    {
        const unsigned long long nOldSize = nSize;
        if (MaxSize() - nOldSize < nIncrease)
            std::_Xlen_string();
        const unsigned long long nNewSize = nOldSize + nIncrease;
        const unsigned long long nOldCapacity = nRes;
        const unsigned long long nNewCapacity = CalculateGrowth(nNewSize);
        char* pNew = static_cast<char*>(sub_0000000140752F30(nNewCapacity + 1));
        nSize = nNewSize;
        nRes = nNewCapacity;
        if (nOldCapacity >= 16)
        {
            char* pOld = pPtr;
            fn(pNew, pOld, nOldSize, args...);
            sub_0000000140752EC0(pOld, nOldCapacity + 1);
            pPtr = pNew;
        }
        else
        {
            fn(pNew, aBuf, nOldSize, args...);
            pPtr = pNew;
        }
        return *this;
    }

    __forceinline void PushBack(char a0) { ((dbg_143549240::Object_143549240*)this)->sub_0000000143549240((unsigned char)a0); }
};

static __forceinline void sub_00000001435CF350(String_140753900* pThis, char c)
{
    pThis->PushBack(c);
}

}
namespace dbg_1403624E0 {
struct sub_0000000143776CB0_Pair;

int sub_0000000140B4BC10(char const*, char const*);   // 0x0000000140B4BC10
static __forceinline int Call_sub_0000000140B4BC10(sub_0000000143776CB0_Pair const* a0, sub_0000000143776CB0_Pair const* a1) { return (int)sub_0000000140B4BC10((char const*)a0, (char const*)a1); }

static __forceinline bool sub_00000001403624E0(void* pArg1, void* pArg2)
{
    return !Call_sub_0000000140B4BC10((sub_0000000143776CB0_Pair const*)pArg1, (sub_0000000143776CB0_Pair const*)pArg2);
}

}
namespace dbg_14358D940 {
static __forceinline long long sub_000000014358D940(char* pThis)
{
    return *(long long*)(pThis + 16);
}

}
namespace dbg_1437C7780 {
struct Object_1437C7780;
struct Object_1437C7780_1;
struct Object_1437C7780_2;
struct Object_1437C7780_3;
struct Object_1437C7780_4;
struct Object_1437C7780_5;
struct Object_1437C7780_6;
struct Object_1437C7780_7;
struct Object_1437C7780_8;
struct Object_1437C7780_8
{
    char _unk0x00[0x1];
    unsigned char an01[1];                  // 0x01
};
struct Object_1437C7780_7
{
    char _unk0x00[0x1];
    unsigned char an01[1];                  // 0x01
};
struct Object_1437C7780_6
{
    char _unk0x00[0x1];
    unsigned char an01[1];                  // 0x01
};
struct Object_1437C7780_5
{
    char _unk0x00[0x1];
    unsigned char an01[1];                  // 0x01
};
struct Object_1437C7780_4
{
    char _unk0x00[0x1];
    unsigned char an01[1];                  // 0x01
};
struct Object_1437C7780_3
{
    char _unk0x00[0x1];
    unsigned char an01[1];                  // 0x01
};
struct Object_1437C7780_2
{
    virtual void Slot0();
    virtual void* Slot1(void*, int);
};
struct Object_1437C7780_1
{
    char _unk0x00[0x1];
    unsigned char an01[1];                  // 0x01
};
struct Object_1437C7780
{
    Object_1437C7780_1* p00;                // 0x00
    Object_1437C7780_1* p08;                // 0x08
    Object_1437C7780_1* p10;                // 0x10
    int n18;                                // 0x18
    char _unk0x1C[0x4];
    Object_1437C7780_1* p20;                // 0x20
    Object_1437C7780_1* p28;                // 0x28
    Object_1437C7780_1* p30;                // 0x30
    Object_1437C7780_1* p38;                // 0x38
    long long n40;                          // 0x40
    Object_1437C7780_2* p48;                // 0x48
};

static __forceinline void* sub_00000001437C7780(Object_1437C7780* pArg1, Object_1437C7780_2* pArg2, void* pArg3, void* pArg4, void* pArg5, int nArg6, void* pArg7, void* pArg8, void* pArg9)
{
    pArg1->p00 = nullptr;
    pArg1->p08 = nullptr;
    pArg1->p10 = nullptr;
    pArg1->n18 = 0;
    pArg1->p20 = nullptr;
    pArg1->p28 = nullptr;
    pArg1->p30 = nullptr;
    pArg1->p38 = nullptr;
    pArg1->n40 = 0;
    pArg1->p48 = nullptr;
    Object_1437C7780_3* pLocal1 = pArg3 ? (Object_1437C7780_3*)strlen((const char*)pArg3) : nullptr;
    Object_1437C7780_4* pLocal2 = pArg4 ? (Object_1437C7780_4*)strlen((const char*)pArg4) : nullptr;
    Object_1437C7780_5* pLocal3 = pArg5 ? (Object_1437C7780_5*)strlen((const char*)pArg5) : nullptr;
    Object_1437C7780_6* pLocal4 = pArg7 ? (Object_1437C7780_6*)strlen((const char*)pArg7) : nullptr;
    Object_1437C7780_7* pLocal5 = pArg8 ? (Object_1437C7780_7*)strlen((const char*)pArg8) : nullptr;
    Object_1437C7780_8* pLocal6 = pArg9 ? (Object_1437C7780_8*)strlen((const char*)pArg9) : nullptr;
    if (pArg3)
        pArg1->n40 = (long long)(&pLocal1->an01[pArg1->n40]);
    if (pArg4)
        pArg1->n40 = (long long)(&pLocal2->an01[pArg1->n40]);
    if (pArg5)
        pArg1->n40 = (long long)(&pLocal3->an01[pArg1->n40]);
    if (pArg7)
        pArg1->n40 = (long long)(&pLocal4->an01[pArg1->n40]);
    if (pArg8)
        pArg1->n40 = (long long)(&pLocal5->an01[pArg1->n40]);
    if (pArg9)
        pArg1->n40 = (long long)(&pLocal6->an01[pArg1->n40]);
    pArg1->p48 = pArg2;
    pArg1->n18 = nArg6;
    if (pArg1->n40 != 0)
    {
        pArg1->p38 = (Object_1437C7780_1*)pArg2->Slot1((void*)pArg1->n40, 16);
        Object_1437C7780_1* pLocal7 = pArg1->p38;
        if (pArg3)
        {
            memcpy(pLocal7, pArg3, (unsigned long long)pLocal1->an01);
            pArg1->p00 = pLocal7;
            pLocal7 = (Object_1437C7780_1*)(&pLocal7->an01[(long long)pLocal1]);
        }
        if (pArg4)
        {
            memcpy(pLocal7, pArg4, (unsigned long long)pLocal2->an01);
            pArg1->p08 = pLocal7;
            pLocal7 = (Object_1437C7780_1*)(&pLocal7->an01[(long long)pLocal2]);
        }
        if (pArg5)
        {
            memcpy(pLocal7, pArg5, (unsigned long long)pLocal3->an01);
            pArg1->p10 = pLocal7;
            pLocal7 = (Object_1437C7780_1*)(&pLocal7->an01[(long long)pLocal3]);
        }
        if (pArg7)
        {
            memcpy(pLocal7, pArg7, (unsigned long long)pLocal4->an01);
            pArg1->p20 = pLocal7;
            pLocal7 = (Object_1437C7780_1*)(&pLocal7->an01[(long long)pLocal4]);
        }
        if (pArg8)
        {
            memcpy(pLocal7, pArg8, (unsigned long long)pLocal5->an01);
            pArg1->p28 = pLocal7;
            pLocal7 = (Object_1437C7780_1*)(&pLocal7->an01[(long long)pLocal5]);
        }
        if (pArg9)
        {
            memcpy(pLocal7, pArg9, (unsigned long long)pLocal6->an01);
            pArg1->p30 = pLocal7;
            pLocal7 = (Object_1437C7780_1*)(&pLocal7->an01[(long long)pLocal6]);
        }
    }
    return pArg1;
}

}
namespace dbg_1437C9380 {
struct Object_1437C9380;
struct Object_1437C9380_1;
struct Object_1437C9380_2;
struct Object_1437C9380
{
    char _unk0x00[0x38];
    void* p38;                          // 0x38
    char _unk0x40[0x8];
    Object_1437C9380_2* p48;            // 0x48
};
struct Object_1437C9380_1
{
    char _unk0x00[0x20];
    void* p20;                          // 0x20
};
struct Object_1437C9380_2
{
    Object_1437C9380_1* p00;            // 0x00
};

static __forceinline void sub_00000001437C9380(Object_1437C9380* pArg1)
{
    void* pLocal1 = pArg1->p48;
    void* pLocal2 = pArg1->p48->p00->p20;
    ((void (*)(void*, void*))pLocal2)(pLocal1, pArg1->p38);
}

}
namespace dbg_1437C7CF0 {
struct UNIT;

static __forceinline UNIT* sub_00000001437C9380(UNIT* a0) { dbg_1437C9380::sub_00000001437C9380((dbg_1437C9380::Object_1437C9380*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_00000001437C7CF0(UNIT* pUnit)
{
    return sub_00000001437C9380(pUnit);
}

}
namespace dbg_1435CFBC0 {
struct Object_1435CFBC0;
struct Object_1435CFBC0
{
    void* _unk0x00[10];
};

static __forceinline bool sub_00000001403624E0(void* a0, void* a1) { return dbg_1403624E0::sub_00000001403624E0((void*)a0, (void*)a1); }
struct Adapter_140AB5FD0;
Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0
static __forceinline void* Call_sub_0000000140AB5FD0() { return (void*)sub_0000000140AB5FD0(); }
static __forceinline void* sub_000000014358D940(void* a0) { return (void*)(unsigned long long)dbg_14358D940::sub_000000014358D940((char*)a0); }
static __forceinline void* sub_00000001437C7780(void* a0, void* a1, void* a2, void* a3, void* a4, int a5, void* a6, void* a7, void* a8) { return (void*)dbg_1437C7780::sub_00000001437C7780((dbg_1437C7780::Object_1437C7780*)a0, (dbg_1437C7780::Object_1437C7780_2*)a1, (void*)a2, (void*)a3, (void*)a4, a5, (void*)a6, (void*)a7, (void*)a8); }
static __forceinline void sub_00000001437C7CF0(void* a0) { dbg_1437C7CF0::sub_00000001437C7CF0((dbg_1437C7CF0::UNIT*)a0); }
bool sub_00000001437C7D90(void*, void*);   // 0x0000000140B54910

static __forceinline bool sub_00000001435CFBC0(void* pArg1)
{
    Object_1435CFBC0 tLocal1;
    sub_00000001437C7780(&tLocal1, Call_sub_0000000140AB5FD0(), nullptr, nullptr, nullptr, 0, nullptr, nullptr, nullptr);
    if (!sub_00000001437C7D90(&tLocal1, pArg1))
    {
        bool bLocal2 = false;
        sub_00000001437C7CF0(&tLocal1);
        return bLocal2;
    }
    bool bLocal3 = sub_00000001403624E0(sub_000000014358D940(&tLocal1), pArg1);
    sub_00000001437C7CF0(&tLocal1);
    return bLocal3;
}

}
struct Object_1435CF170;
struct Object_1435CF170_1;
struct Object_1435CF170_2;
struct Object_1435CF170_2
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, void*);
};
struct Object_1435CF170_1
{
    char _unk0x00[0xA00];
    Object_1435CF170_2* pA00;               // 0xA00
};
struct Object_1435CF170
{
    char _unk0x00[0x10];
    Object_1435CF170_1* p10;                // 0x10
    char _unk0x18[0x28];
    unsigned char n40;                      // 0x40
    char _unk0x41[0x1F];
    unsigned char n60;                      // 0x60
    char _unk0x61[0x1F];
    unsigned char n80;                      // 0x80
    char _unk0x81[0x7];
    void* p88;                              // 0x88
    void* p90;                              // 0x90
    void* p98;                              // 0x98
    unsigned char nA0;                      // 0xA0
};

static __forceinline bool bcIsStrNullOrEmpty(char* a0) { return dbg_140362310::bcIsStrNullOrEmpty((char*)a0); }
static __forceinline void* tactResultString(unsigned char a0) { return (void*)dbg_143533950::tactResultString((unsigned char)a0); }
static __forceinline void sub_00000001435442B0(void* a0, void* a1) { dbg_1435442B0::sub_00000001435442B0((void*)a0, (void*)a1); }
static __forceinline void sub_00000001435CF350(void* a0, unsigned char a1) { dbg_1435CF350::sub_00000001435CF350((dbg_1435CF350::String_140753900*)a0, (char)a1); }
void sub_00000001435CF380(void*);   // 0x0000000140AE0820
static __forceinline bool sub_00000001435CFBC0(void* a0) { return dbg_1435CFBC0::sub_00000001435CFBC0((void*)a0); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140AE0630
void sub_0000000140AE0630(Object_1435CF170* pArg1, void* pArg2, void* pArg3, void* pArg4, unsigned char nArg5, void* pArg6, void* pArg7)
{
    if (!sub_00000001435CFBC0(pArg3))
    {
        unsigned char nLocal1 = 3;
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\async_state\\async_dns_resolve_state.cpp", 49, (char const*)"Invalid url specified while performing host resolution for '%s'. Error (%d): %s", pArg3, nLocal1, tactResultString(nLocal1));
        sub_00000001435CF350(pArg1, nLocal1);
        return;
    }
    if (bcIsStrNullOrEmpty((char*)pArg4))
    {
        unsigned char nLocal2 = 3;
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\async_state\\async_dns_resolve_state.cpp", 58, (char const*)"Service must be specified in order to perform host resolution for '%s'. Error (%d): %s", pArg3, nLocal2, tactResultString(nLocal2));
        sub_00000001435CF350(pArg1, nLocal2);
        return;
    }
    sub_00000001435442B0(&pArg1->n40, pArg3);
    sub_00000001435442B0(&pArg1->n60, pArg4);
    pArg1->n80 = 1;   // the release passes nothing else
    pArg1->p88 = pArg2;
    pArg1->p90 = pArg6;
    pArg1->p98 = pArg7;
    pArg1->nA0 = 1;
    pArg1->p10->pA00->Slot2((void*)sub_00000001435CF380, pArg1);
}
