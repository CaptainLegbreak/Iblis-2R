#include <cstring>
#include <new>
// The Debug build's source for this function (Iblis-2R-Debug 0x141833380) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17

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

struct Interface_1417D4D50
{
    virtual void vf0();
    virtual void* vf1(long long, long long);
};

typedef void* (*AllocHook)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
static AllocHook g_0000000141E09430;   // 0x0000000141E09430
// static: the link saw that nothing takes this pointer's address, so stores through other pointers leave it alone.
namespace bc {
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
static __forceinline IAllocator_415AEB00* Ask_sub_0000000140B3AC60() { return sub_0000000140B3AC60(); }
}

static __forceinline void* sub_00000001417D4D50(int nArg1, int nArg2, void* pArg3, int nArg4, void* pArg5)
{
    if (g_0000000141E09430)
    {
        AllocHook pLocal1 = g_0000000141E09430;
        return pLocal1(nArg1, nArg2, (const char*)pArg3, nArg4, (const char*)pArg5);
    }
    return ((Interface_1417D4D50*)bc::Ask_sub_0000000140B3AC60())->vf1((long long)nArg1, (long long)nArg2);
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
static __forceinline IAllocator_415AEB00* Ask_sub_0000000140B3AC60() { return sub_0000000140B3AC60(); }
}

static __forceinline void FreeMemory_140727C50(void* pArg1)
{
    if (g_0000000141E09438)
    {
        ((void (*)(void*))g_0000000141E09438)(pArg1);
        return;
    }
    void* pLocal1 = bc::Ask_sub_0000000140B3AC60();
    ((Interface_1417D4DE0*)pLocal1)->vf4(pArg1);
}

}
namespace dbg_14182F0E0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14182F0E0;
struct Object_14182F0E0
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};

static __forceinline void* sub_00000001404AA3B0(void* a0, void* a1) { return (void*)dbg_1404AA3B0::sub_00000001404AA3B0((int*)a0, (int*)a1); }
static __forceinline void* sub_00000001417D4D50(int a0, int a1, void* a2, int a3, void* a4) { return (void*)dbg_1417D4D50::sub_00000001417D4D50(a0, a1, (void*)a2, a3, (void*)a4); }
static __forceinline void FreeMemory_140727C50(void* a0) { dbg_1417D4DE0::FreeMemory_140727C50((void*)a0); }

static __forceinline void sub_000000014182F0E0(Object_14182F0E0* pArg1)
{
    BC_ASSERT_TEXT(*(int*)sub_00000001404AA3B0(&nLocal2, &nLocal1) > pArg1->n08, "bcMax(2, m_capacity + (m_capacity >> 1)) > m_capacity");
    int nLocal3 = (pArg1->n08 >> 1) + pArg1->n08;
    int nLocal4 = 2;
    pArg1->n08 = *(int*)sub_00000001404AA3B0(&nLocal4, &nLocal3);
    void* newData = sub_00000001417D4D50((int)((long long)pArg1->n08 << 2), 16, (void*)"", 0, (void*)"");
    BC_ASSERT(newData != nullptr);
    memcpy(newData, pArg1->p00, (long long)pArg1->n0C << 2);
    FreeMemory_140727C50(pArg1->p00);
    pArg1->p00 = newData;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
struct Object_141833380;
struct Object_141833380
{
    int* p00;                               // 0x00
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};

static __forceinline void sub_000000014182F0E0(void* a0) { dbg_14182F0E0::sub_000000014182F0E0((dbg_14182F0E0::Object_14182F0E0*)a0); }

// 0x00000001406F2F60
int sub_00000001406F2F60(Object_141833380* pArg1, int* pArg2)
{
    if (pArg1->n0C == pArg1->n08)
        sub_000000014182F0E0(pArg1);
    int nLocal1 = pArg1->n0C;
    pArg1->p00[nLocal1] = *pArg2;
    ++pArg1->n0C;
    return nLocal1;
}

