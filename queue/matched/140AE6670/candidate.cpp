// The Debug build's source for this function (Iblis-2R-Debug 0x14360EB70) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "intrin.h"
namespace dbg_140344000 {
static __forceinline void* sub_0000000140344000(unsigned int* pArg1, unsigned int* pArg2)
{
    unsigned int* pLocal1 = *pArg1 < *pArg2 ? pArg1 : pArg2;
    return pLocal1;
}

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
    _mm_mfence();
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
namespace dbg_143601FC0 {
static __forceinline void sub_0000000141A0DF10(void* a0) { dbg_141A0DF10::sub_0000000141A0DF10((dbg_141A0DF10::Object_141A0DF10*)a0); }

static __forceinline void sub_0000000143601FC0(void** ppData)
{
    if (*ppData)
    {
        sub_0000000141A0DF10(*ppData);
    }
}

}
namespace dbg_140343B10 {
struct Object_1405474D0;
struct Object_1405474D0
{
    int n00;                            // 0x00
};

static __forceinline int sub_0000000140343B10(void* pArg1, Object_1405474D0* pArg2, int nArg3)
{
    int nLocal1 = 0;
    nLocal1 += pArg2->n00;
    int nLocal2 = nLocal1;
    int nLocal3 = _InterlockedExchangeAdd((volatile long*)pArg1, nLocal2);
    int nLocal4 = nLocal3;
    return nLocal4;
}

}
namespace dbg_140343BF0 {
static __forceinline int sub_0000000140343B10(void* a0, void* a1, int a2) { return dbg_140343B10::sub_0000000140343B10((void*)a0, (dbg_140343B10::Object_1405474D0*)a1, a2); }

static __forceinline int sub_0000000140343BF0(void* pArg1, int nArg2)
{
    int nLocal1 = 1;
    return sub_0000000140343B10(pArg1, &nLocal1, nArg2) + 1;
}

}
namespace dbg_142A28240 {
struct Object_142A28240;
struct Object_142A28240
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline int sub_0000000140343BF0(void* a0, int a1) { return dbg_140343BF0::sub_0000000140343BF0((void*)a0, a1); }

static __forceinline int sub_0000000142A28240(Object_142A28240* pArg1)
{
    return sub_0000000140343BF0(&pArg1->n08, 0);
}

}
namespace dbg_14360F3E0 {
struct Object_141A0DF10;
struct Object_142A28240;

static __forceinline void sub_0000000141A0DF10(Object_141A0DF10* a0) { dbg_141A0DF10::sub_0000000141A0DF10((dbg_141A0DF10::Object_141A0DF10*)a0); }
static __forceinline int sub_0000000142A28240(Object_142A28240* a0) { return dbg_142A28240::sub_0000000142A28240((dbg_142A28240::Object_142A28240*)a0); }

static __forceinline void sub_000000014360F3E0(Object_142A28240** pArg1, Object_142A28240* p)
{
    if (*pArg1 != p)
    {
        Object_142A28240* prev = *pArg1;
        *pArg1 = p;
        if (*pArg1)
            sub_0000000142A28240(*pArg1);
        if (prev)
            sub_0000000141A0DF10((Object_141A0DF10*)prev);
    }
}

}
namespace dbg_14360CE50 {
static __forceinline void sub_000000014360F3E0(void* a0, void* a1) { dbg_14360F3E0::sub_000000014360F3E0((dbg_14360F3E0::Object_142A28240**)a0, (dbg_14360F3E0::Object_142A28240*)a1); }

static __forceinline void* sub_000000014360CE50(void* pArg1, void** pArg2)
{
    sub_000000014360F3E0(pArg1, *pArg2);
    return pArg1;
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14360EB70;
struct Object_14360EB70_1;
struct Object_14360EB70_2;
struct Object_14360EB70_2
{
    void* p00;                              // 0x00
};
struct Object_14360EB70_1
{
    void* p00;                              // 0x00
    char _unk0x08[0x8];
    unsigned char n10;                      // 0x10
    char _unk0x11[0x7];
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    long long n28;                          // 0x28
    unsigned long long n30;                 // 0x30
    unsigned int n38;                       // 0x38
    char _unk0x3C[0x4];
    int n40;                                // 0x40
    char _unk0x44[0xC];
    unsigned long long n50;                 // 0x50
    unsigned int n58;                       // 0x58
    unsigned char n5C;                      // 0x5C
    char _unk0x5D[0x3];
    long long n60;                          // 0x60
    long long n68;                          // 0x68
    unsigned long long n70;                 // 0x70
    unsigned int n78;                       // 0x78
    char _unk0x7C[0x4];
    int n80;                                // 0x80
};
struct Object_14360EB70
{
    void sub_000000014360EB70(Object_14360EB70_1* pArg2, void* pArg3, long long nArg4, unsigned long long nArg5, unsigned int nArg6, void* pArg7, void* pArg8);
    char _unk0x00[0xC];
    unsigned int cachePageSize;             // 0x0C
};

static __forceinline void* sub_0000000140344000(void* a0, void* a1) { return (void*)dbg_140344000::sub_0000000140344000((unsigned int*)a0, (unsigned int*)a1); }
static __forceinline void sub_0000000143601FC0(void* a0) { dbg_143601FC0::sub_0000000143601FC0((void**)a0); }
static __forceinline void* sub_000000014360CE50(void* a0, void* a1) { return (void*)dbg_14360CE50::sub_000000014360CE50((void*)a0, (void**)a1); }

// 0x0000000140AE6670
void Object_14360EB70::sub_000000014360EB70(Object_14360EB70_1* pArg2, void* pArg3, long long nArg4, unsigned long long nArg5, unsigned int nArg6, void* pArg7, void* pArg8)
{
    long long nLocal1 = nArg4;
    unsigned long long nLocal2 = nArg5 & ~((unsigned long long)this->cachePageSize - 1);
    unsigned int remainingSize = nArg6;
    sub_000000014360CE50(&pArg2->n10, pArg3);
    if (nArg5 > nLocal2)
    {
        int nLocal3 = (int)(nArg5 - nLocal2);
        pArg2->n30 = nLocal2;
        int nLocal4 = this->cachePageSize - nLocal3;
        pArg2->n38 = *(unsigned int*)sub_0000000140344000(&nLocal4, &remainingSize);
        pArg2->n28 = nLocal1;
        pArg2->n40 = nLocal3;
        nLocal1 = nLocal1 + (unsigned long long)pArg2->n38;
        nLocal2 += (unsigned long long)this->cachePageSize;
        remainingSize -= pArg2->n38;
    }
    if (remainingSize >= this->cachePageSize)
    {
        pArg2->n50 = nLocal2;
        pArg2->n58 = remainingSize & ~(this->cachePageSize - 1);
        pArg2->n60 = nLocal1;
        pArg2->n5C = 0;
        nLocal1 = nLocal1 + (unsigned long long)pArg2->n58;
        nLocal2 += (unsigned long long)pArg2->n58;
        remainingSize -= pArg2->n58;
    }
    if (remainingSize > 0)
    {
        BC_ASSERT(remainingSize < cachePageSize);
        pArg2->n70 = nLocal2;
        pArg2->n78 = remainingSize;
        pArg2->n68 = nLocal1;
        pArg2->n80 = 0;
        nLocal1 = nLocal1 + (unsigned long long)remainingSize;
        remainingSize -= remainingSize;
    }
    BC_ASSERT_TEXT(nLocal1 == nArg4 + (unsigned long long)nArg6, "currentDst == static_cast<uint8*>(dst) + size");
    Object_14360EB70_2 tLocal5 = {};
    pArg2->p00 = tLocal5.p00;
    pArg2->p18 = pArg7;
    pArg2->p20 = pArg8;
    sub_0000000143601FC0(pArg3);
}
