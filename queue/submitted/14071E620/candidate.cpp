// The Debug build's source for this function (Iblis-2R-Debug 0x1418A7850) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
namespace dbg_1404AA3B0 {
static __forceinline void* sub_00000001404AA3B0(int* pArg1, int* pArg2)
{
    int* pLocal1 = *pArg1 > *pArg2 ? pArg1 : pArg2;
    return pLocal1;
}

}
namespace dbg_1417D4D50 {
struct IAllocator_415AEB00;
struct Object_1417D4D50;
struct Object_1417D4D50_1;
struct Object_1417D4D50
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
};
struct Object_1417D4D50_1
{
    Object_1417D4D50* p00;              // 0x00
};

typedef void* (*AllocHook_1406FD840)(int, int, const char*, int, const char*);
// non-original: static, because the link knew that nothing takes its address
static AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430
namespace bc {
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
}

static __forceinline void* sub_00000001417D4D50(int nArg1, int nArg2, const char* pArg3, int nArg4, const char* pArg5)
{
    if (g_0000000141E09430)
    {
        return g_0000000141E09430(nArg1, nArg2, pArg3, nArg4, pArg5);
    }
    Object_1417D4D50_1* pLocal2 = (Object_1417D4D50_1*)bc::sub_0000000140B3AC60();
    void* pLocal3 = pLocal2->p00->p08;
    return ((void* (*)(void*, void*, void*))pLocal3)(pLocal2, (void*)(long long)nArg1, (void*)(long long)nArg2);
}

}
namespace dbg_1417D4DE0 {
struct IAllocator_415AEB00;
struct Interface_1417D4DE0
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

extern void* g_0000000141E09438;   // 0x0000000141E09438
// iblis: differs the debug build's source gives it this type
namespace bc {
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
}

static __forceinline void FreeMemory_140727C50(void* pArg1)
{
    if (g_0000000141E09438)
    {
        ((void (*)(void*))g_0000000141E09438)(pArg1);
        return;
    }
    void* pLocal1 = bc::sub_0000000140B3AC60();
    ((Interface_1417D4DE0*)pLocal1)->vf4(pArg1);
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1418A7850;
struct Object_1418A7850_1;
struct Object_1418A7850_1
{
    char _unk0x00[0x20];
    void* p20;                              // 0x20
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    int n34;                                // 0x34
    char _unk0x38[0x8];
};
struct Object_1418A7850
{
    int sub_00000001418A7850();
    Object_1418A7850_1* p00;                // 0x00
    int m_capacity;                         // 0x08
    int m_count;                            // 0x0C
    int n10;                                // 0x10
    char _unk0x14[0xC];
    unsigned char m_ownsNodeMemory;         // 0x20
};

static __forceinline void* bcMax(void* a0, void* a1) { return (void*)dbg_1404AA3B0::sub_00000001404AA3B0((int*)a0, (int*)a1); }
static __forceinline void* sub_00000001417D4D50(int a0, int a1, const char* a2, int a3, const char* a4) { return (void*)dbg_1417D4D50::sub_00000001417D4D50(a0, a1, a2, a3, a4); }
static __forceinline void FreeMemory_140727C50(void* a0) { dbg_1417D4DE0::FreeMemory_140727C50((void*)a0); }

// 0x000000014071E620
int Object_1418A7850::sub_00000001418A7850()
{
    BC_ASSERT(m_ownsNodeMemory);
    if (this->n10 == -1)
    {
        BC_ASSERT(m_count == m_capacity);
        Object_1418A7850_1* pLocal1 = this->p00;
        this->m_capacity = this->m_capacity / 2 + this->m_capacity;
        int nLocal2 = 8;
        this->m_capacity = *(int*)bcMax(&this->m_capacity, &nLocal2);
        this->p00 = (Object_1418A7850_1*)sub_00000001417D4D50((int)((long long)this->m_capacity * 64), 64, "", 0, "");
        BC_ASSERT_TEXT((!pLocal1 ? 1 : 0) == (this->m_count == 0 ? 1 : 0), "(oldNodes == nullptr) == (m_count == 0)");
        if (pLocal1)
            memcpy(this->p00, (const void*)pLocal1, (long long)this->m_count * 64);
        memset(&this->p00[this->m_count], 0, (long long)(this->m_capacity - this->m_count) * 64);
        FreeMemory_140727C50(pLocal1);
        for (int nLocal3 = this->m_count; nLocal3 < this->m_capacity; ++nLocal3)
        {
            this->p00[nLocal3].n28 = nLocal3 + 1;
            this->p00[nLocal3].n2C = 0x69F6BC7;
            this->p00[nLocal3].n30 = 0x69F6BC7;
            this->p00[nLocal3].n34 = -1;
            this->p00[nLocal3].p20 = nullptr;
        }
        this->p00[this->m_capacity - 1].n28 = -1;
        this->n10 = this->m_count;
    }
    int nLocal4 = this->n10;
    this->n10 = this->p00[nLocal4].n28;
    this->p00[nLocal4].n28 = -1;
    this->p00[nLocal4].n2C = -1;
    this->p00[nLocal4].n30 = -1;
    this->p00[nLocal4].n34 = 0;
    this->p00[nLocal4].p20 = nullptr;
    ++this->m_count;
    return nLocal4;
}
