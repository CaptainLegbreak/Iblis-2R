#include <atomic>
// The Debug build's source for this function (Iblis-2R-Debug 0x143552D60) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14355B420 {
static __forceinline void sub_000000014355B420(void* pArg1, void* pArg2)
{
}

}
namespace dbg_14355A8E0 {
static __forceinline void sub_000000014355B420(void* a0, void* a1) { dbg_14355B420::sub_000000014355B420((void*)a0, (void*)a1); }

static __forceinline void sub_000000014355A8E0(void* pArg1, int nArg2)
{
    if (0 != 0)
        sub_000000014355B420(&pArg1, &nArg2);
}

}
namespace dbg_14355A9F0 {
extern "C" void* memcpy(void*, const void*, unsigned long long);

static __forceinline void sub_000000014355A9F0(void* destPtr, void* sourcePtr, unsigned int count)
{
    if (count)
    {
        memcpy(destPtr, sourcePtr, (unsigned long long)count << 3);
    }
}

}
namespace dbg_14355EFC0 {
#define BC_ASSERT(...) ((void)0)
struct Object_14355EFC0;
struct Object_14355EFC0
{
    void sub_000000014355EFC0(unsigned int index);
    char _unk0x00[0x8];
    void** p08;                             // 0x08
    unsigned int m_size;                    // 0x10
};

static __forceinline void sub_000000014355A8E0(void* a0, int a1) { dbg_14355A8E0::sub_000000014355A8E0((void*)a0, a1); }
static __forceinline void sub_000000014355A9F0(void* a0, void* a1, int a2) { dbg_14355A9F0::sub_000000014355A9F0((void*)a0, (void*)a1, (unsigned int)a2); }

__forceinline void Object_14355EFC0::sub_000000014355EFC0(unsigned int index)
{
    BC_ASSERT(index < m_size);
    sub_000000014355A8E0(&this->p08[(unsigned long long)index], 1);
    if (index < this->m_size - 1)
        sub_000000014355A9F0(&this->p08[(unsigned long long)index], &this->p08[(unsigned long long)this->m_size - 1], 1);
    --this->m_size;
}
#undef BC_ASSERT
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
namespace dbg_143552CD0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum class Byte : unsigned char {};
struct Object_143552CD0;
struct Object_143552CD0
{
    char _unk0x00[0x50];
    unsigned char n50;                      // 0x50
    char _unk0x51[0x4F];
    unsigned char nA0;                      // 0xA0
    char _unk0xA1[0x8F];
    unsigned char n130;                     // 0x130
};

static __forceinline void sub_0000000143549240(void* a0, unsigned char a1) { ((dbg_143549240::Object_143549240*)a0)->sub_0000000143549240((unsigned char)a1); }

static __forceinline void sub_0000000143552CD0(Object_143552CD0* pArg1, unsigned char nArg2)
{
    BC_ASSERT_TEXT(sub_000000014355F270(&pArg1->n130), "m_contextPool.IsEmpty()");
    if (pArg1->nA0 && Byte(nArg2) == Byte(0))
        nArg2 = 14;
    pArg1->n50 = 16;
    sub_0000000143549240(pArg1, nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14355C970 {
#define BC_ASSERT(...) ((void)0)
struct Object_14355C970;
struct Object_14355C970
{
    void* sub_000000014355C970(unsigned int index);
    char _unk0x00[0x8];
    void** p08;                             // 0x08
    unsigned int m_size;                    // 0x10
};

__forceinline void* Object_14355C970::sub_000000014355C970(unsigned int index)
{
    BC_ASSERT(index < m_size);
    return &this->p08[(unsigned long long)index];
}
#undef BC_ASSERT
}
namespace dbg_14355B460 {
static __forceinline void sub_000000014355B460(void* pArg1)
{
}

}
namespace dbg_14355B230 {
static __forceinline void sub_000000014355B460(void* a0) { dbg_14355B460::sub_000000014355B460((void*)a0); }

static __forceinline void sub_000000014355B230(void* pArg1)
{
    if (0 != 0)
        sub_000000014355B460(&pArg1);
}

}
namespace dbg_14055F300 {
static __forceinline void sub_000000014055F300(void* pArg1)
{
}

}
namespace dbg_14055FA70 {
static __forceinline void sub_000000014055FA70(void* pArg1)
{
}

}
namespace dbg_14355F0B0 {
struct Object_14046D0C0;
struct Object_14046D0C0
{
    char _unk0x00[0x98];
    unsigned char n98;                      // 0x98
};

static __forceinline void sub_000000014055F300(void* a0) { dbg_14055F300::sub_000000014055F300((void*)a0); }
static __forceinline void sub_000000014055FA70(void* a0) { dbg_14055FA70::sub_000000014055FA70((void*)a0); }
namespace _bcObjectPoolBase {
void sub_0000000140B4DDE0(void*, char*);   // 0x0000000140B4DDE0
static __forceinline void Call_sub_0000000140B4DDE0(void* a0, void* a1) { sub_0000000140B4DDE0((void*)a0, (char*)a1); }
}

static __forceinline void sub_000000014355F0B0(Object_14046D0C0* pArg1, void* pArg2)
{
    sub_000000014055F300(&pArg1->n98);
    _bcObjectPoolBase::Call_sub_0000000140B4DDE0(pArg1, pArg2);
    sub_000000014055FA70(&pArg1->n98);
}

}
namespace dbg_14355EF80 {
static __forceinline void sub_000000014355B230(void* a0) { dbg_14355B230::sub_000000014355B230((void*)a0); }
static __forceinline void sub_000000014355F0B0(void* a0, void* a1) { dbg_14355F0B0::sub_000000014355F0B0((dbg_14355F0B0::Object_14046D0C0*)a0, (void*)a1); }

static __forceinline void sub_000000014355EF80(void* pArg1, void* pArg2)
{
    sub_000000014355B230(pArg2);
    sub_000000014355F0B0(pArg1, pArg2);
}

}
namespace dbg_14355F270 {
struct Object_1409212C0;
struct Object_1409212C0
{
    char _unk0x00[0x88];
    std::atomic<int> n88;                            // 0x88
};

static __forceinline bool sub_000000014355F270(Object_1409212C0* pArg1)
{
    return !pArg1->n88.load();
}

}
namespace dbg_14355F4C0 {
static __forceinline int sub_000000014355F4C0(char* pThis)
{
    return *(int*)(pThis + 16);
}

}
namespace dbg_14355F8E0 {
static __forceinline long long sub_000000014355F8E0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_14355F940 {
struct Object_1434E56C0;
struct Object_1434E56C0
{
    char _unk0x00[0x8];
    void** p08;                             // 0x08
    unsigned int n10;                       // 0x10
};

static __forceinline void* sub_000000014355F940(Object_1434E56C0* pArg1)
{
    return &pArg1->p08[(unsigned long long)pArg1->n10];
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14354B2D0;
struct Object_14354B2D0_1;
struct Object_143552D60;
struct Object_143552D60_1;
struct Object_143552D60_2;
struct Object_143552D60_3;
struct Object_14355EFC0;
struct Object_143552D60_3
{
    char _unk0x00[0x20];
    Object_14354B2D0* p20;                  // 0x20
};
struct Object_143552D60_2
{
    char _unk0x00[0x338];
    unsigned char n338;                     // 0x338
};
struct Object_143552D60_1
{
    char _unk0x00[0x10];
    Object_143552D60_2* p10;                // 0x10
    char _unk0x18[0x38];
    unsigned char n50;                      // 0x50
    char _unk0x51[0x6F];
    Object_14354B2D0* pC0;                  // 0xC0
    char _unk0xC8[0x68];
    unsigned char n130;                     // 0x130
    char _unk0x131[0x97];
    unsigned char n1C8;                     // 0x1C8
    char _unk0x1C9[0x2F];
    void* p1F8;                             // 0x1F8
};
struct Object_143552D60
{
    char _unk0x00[0x28];
    void* p28;                              // 0x28
};
struct Object_14355EFC0
{
    __forceinline void sub_000000014355EFC0(unsigned int a0) { ((dbg_14355EFC0::Object_14355EFC0*)this)->sub_000000014355EFC0((unsigned int)a0); }
};

extern char g_0000000148214588[];
struct Tact_140AB3C20;
void sub_0000000140AB3C20(Tact_140AB3C20*, long long);   // 0x0000000140AB3C20
static __forceinline void Call_sub_0000000140AB3C20(void* a0, void* a1) { sub_0000000140AB3C20((Tact_140AB3C20*)a0, (long long)(unsigned long long)a1); }
struct Manager_140ABA850;
struct Item_140ABA850;
bool sub_0000000140ABA850(Manager_140ABA850*, Item_140ABA850*);   // 0x0000000140ABA850
static __forceinline unsigned char Call_sub_0000000140ABA850(Object_14354B2D0_1* a0, Object_14354B2D0* a1) { return (unsigned char)sub_0000000140ABA850((Manager_140ABA850*)a0, (Item_140ABA850*)a1); }
static __forceinline void sub_0000000143552CD0(void* a0, unsigned char a1) { dbg_143552CD0::sub_0000000143552CD0((dbg_143552CD0::Object_143552CD0*)a0, (unsigned char)a1); }

static __forceinline void* sub_000000014355C970(void* a0, unsigned int a1) { return (void*)((dbg_14355C970::Object_14355C970*)a0)->sub_000000014355C970((unsigned int)a1); }
static __forceinline void sub_000000014355EF80(void* a0, void* a1) { dbg_14355EF80::sub_000000014355EF80((void*)a0, (void*)a1); }
static __forceinline bool sub_000000014355F270(void* a0) { return dbg_14355F270::sub_000000014355F270((dbg_14355F270::Object_1409212C0*)a0); }

static __forceinline int sub_000000014355F4C0(void* a0) { return dbg_14355F4C0::sub_000000014355F4C0((char*)a0); }
static __forceinline void* sub_000000014355F8E0(void* a0) { return (void*)(unsigned long long)dbg_14355F8E0::sub_000000014355F8E0((char*)a0); }
static __forceinline void* sub_000000014355F940(void* a0) { return (void*)dbg_14355F940::sub_000000014355F940((dbg_14355F940::Object_1434E56C0*)a0); }

// 0x0000000140ABDF60
void sub_0000000140ABDF60(Object_143552D60_1* pArg1)
{
    Object_143552D60** pLocal1;
    void* pLocal2;
    Object_143552D60** pLocal3;
    unsigned int nLocal4;
    switch (pArg1->n50)
    {
    case 0:
    case 1:
        sub_0000000143552CD0(pArg1, 2);
        break;
    case 3:
    case 5:
        if (Call_sub_0000000140ABA850((Object_14354B2D0_1*)(&pArg1->p10->n338), pArg1->pC0))
        {
            pArg1->pC0 = nullptr;
            sub_0000000143552CD0(pArg1, 2);
        }
        break;
    case 7:
        nLocal4 = 0;
        while (nLocal4 < sub_000000014355F4C0(&pArg1->n1C8))
        {
            Object_143552D60_3* pLocal5 = *(Object_143552D60_3**)sub_000000014355C970(&pArg1->n1C8, nLocal4);
            if (Call_sub_0000000140ABA850((Object_14354B2D0_1*)(&pArg1->p10->n338), pLocal5->p20))
            {
                sub_000000014355EF80(&pArg1->n130, pLocal5);
                ((Object_14355EFC0*)(&pArg1->n1C8))->sub_000000014355EFC0(nLocal4);
            }
            else
                ++nLocal4;
        }
        if (sub_000000014355F270(&pArg1->n130))
        {
            BC_ASSERT_TEXT(sub_000000014355F2B0(&pArg1->n1C8), "m_contextPtrs.IsEmpty()");
            sub_0000000143552CD0(pArg1, 2);
            break;
        }
        break;
    case 11:
        BC_ASSERT_TEXT(sub_000000014355C920(&pArg1->p1F8, g_0000000148214588), "m_patchOp != tactInvalidAsyncOp");
        Call_sub_0000000140AB3C20(pArg1->p10, pArg1->p1F8);
        break;
    case 14:
        pLocal2 = &pArg1->n1C8;
        pLocal3 = (Object_143552D60**)sub_000000014355F8E0(pLocal2);
        pLocal1 = (Object_143552D60**)sub_000000014355F940(pLocal2);
        for (; pLocal3 != pLocal1; ++pLocal3)
        {
            Object_143552D60* pLocal6 = *pLocal3;
            BC_ASSERT_TEXT(sub_000000014355C920(&pLocal6->p28, g_0000000148214588), "ctx->op != tactInvalidAsyncOp");
            Call_sub_0000000140AB3C20(pArg1->p10, pLocal6->p28);
        }
    }
}
