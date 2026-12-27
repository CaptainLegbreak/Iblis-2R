// The Debug build's source for this function (Iblis-2R-Debug 0x1433264F0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "malloc.h"
namespace dbg_14101D360 {
struct Object_14101D360;
struct Object_14101D360
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    char _unk0x02[0x2];
    int n04;                                // 0x04
};

static __forceinline void* sub_000000014101D360(Object_14101D360* pArg1, unsigned char nArg2)
{
    pArg1->n00 = nArg2;
    pArg1->n01 = 0;
    pArg1->n04 = 0;
    return pArg1;
}

}
namespace dbg_1432806B0 {
static __forceinline long long sub_00000001432806B0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_1432D76E0 {
static __forceinline int sub_00000001432D76E0(void* pArg1)
{
    return 5;
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14101D360;
struct Object_1433264F0;
struct Object_1433264F0_1;
struct Object_1433264F0_2;
struct Object_1433264F0_3;
struct Object_1433264F0_4;
struct Object_1433264F0_5;
struct Object_1433264F0_6;
struct Object_1433264F0
{
    unsigned long long n00;             // 0x00
};
struct Object_1433264F0_1
{
    Object_1433264F0* p00;              // 0x00
    Object_1433264F0_3* p08;            // 0x08
    Object_1433264F0_2* p10;            // 0x10
};
struct Object_1433264F0_2
{
    void* p00;                          // 0x00
};
struct Object_1433264F0_3
{
    char _unk0x00[0x288];
    void* p288;                         // 0x288
};
struct Object_1433264F0_4
{
    char _unk0x00[0x4];
    unsigned int n04;                   // 0x04
    int n08;                            // 0x08
    char _unk0x0C[0x4];
    void* p10;                          // 0x10
};
struct Object_1433264F0_5
{
    long long _unk0x00[1];
};
struct Object_1433264F0_6
{
    void* p00;                          // 0x00
};
struct Interface_1433264F0
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, void*, void*);
};

extern char g_00000001416764AC[];   // 0x00000001416764AC
static __forceinline void* sub_000000014101D360(Object_14101D360* a0, unsigned char a1) { return (void*)dbg_14101D360::sub_000000014101D360((dbg_14101D360::Object_14101D360*)a0, (unsigned char)a1); }
static __forceinline void* sub_00000001432806B0(void* a0) { return (void*)(unsigned long long)dbg_1432806B0::sub_00000001432806B0((char*)a0); }
void sub_00000001409A28B0(void*, unsigned char, void*, void*, int, void*, ...);   // 0x00000001409A28B0
// iblis: differs the debug build's source gives it this prototype
static __forceinline int sub_00000001432D76E0(void* a0) { return dbg_1432D76E0::sub_00000001432D76E0((void*)a0); }

// 0x00000001409D12B0
void sub_00000001409D12B0(Object_1433264F0_1* pArg1)
{
    Object_1433264F0_4* pLocal1 = (Object_1433264F0_4*)_alloca(pArg1->p00->n00);
    ((Interface_1433264F0*)pArg1->p08->p288)->vf5(pArg1->p10->p00, pLocal1, pArg1->p00);
    BC_ASSERT_TEXT(pLocal1->n04 < (unsigned int)sub_00000001432D76E0(g_00000001416764AC), "uint32(msg->Severity) < bcCountOf(logLevels)");
    unsigned char nLocal2 = ((unsigned char*)g_00000001416764AC)[pLocal1->n04];
    Object_1433264F0_5 tLocal4;

    sub_00000001409A28B0(sub_00000001432806B0(pArg1->p08), nLocal2, 0, ((Object_1433264F0_6*)((Object_1433264F0_6*)sub_000000014101D360((Object_14101D360*)(&tLocal4), 1)))->p00, 1, (void*)"D3D11: %s (%d)", pLocal1->p10, pLocal1->n08);
}
