// The Debug build's source for this function (Iblis-2R-Debug 0x1403B98B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_14100AF60 {
struct Object_14100AF60;
struct Object_14100AF60
{
    int n00;                                // 0x00
    int n04;                                // 0x04
};

#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void* sub_000000014100AF60(int nArg1)
{
    Object_14100AF60 tLocal1 = {};
    switch (nArg1)
    {
    case 0:
        tLocal1.n00 = 640;
        tLocal1.n04 = 480;
        break;
    case 1:
        tLocal1.n00 = 800;
        tLocal1.n04 = 600;
        break;
    case -1:
    default:
        (void)(0 || (_wassert((wchar_t const*)L"false", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Prism\\src\\D2Prism.cpp", 0x57A), 0));
    }
    return (void*)*(long long*)&tLocal1;
}
#undef _wassert
}
namespace dbg_1416CC840 {
extern int g_000000014190A1C4;   // 0x000000014190A1C4

static __forceinline int sub_00000001416CC840()
{
    return g_000000014190A1C4;
}

}
namespace dbg_1410006F0 {
struct Object_1410006F0;
struct Object_1410006F0_1;
struct Object_1410006F0
{
    int n00;                            // 0x00
};
struct Object_1410006F0_1
{
    int n00;                            // 0x00
};

static __forceinline void* sub_000000014100AF60(int a0) { return (void*)dbg_14100AF60::sub_000000014100AF60(a0); }
static __forceinline int sub_00000001416CC840() { return dbg_1416CC840::sub_00000001416CC840(); }

static __forceinline void sub_00000001410006F0(Object_1410006F0* pArg1, Object_1410006F0_1* pArg2)
{
    struct W_pLocal1_0 { void* v; }; W_pLocal1_0 w_pLocal1; w_pLocal1.v = sub_000000014100AF60(sub_00000001416CC840()); void*& pLocal1 = w_pLocal1.v;
    if (pArg1)
    {
        pArg1->n00 = *(int*)((char*)&pLocal1 + 0);
    }
    if (pArg2)
    {
        pArg2->n00 = *(int*)((char*)&pLocal1 + 4);
    }
}

}
struct Object_1403B98B0;
struct Object_1403B98B0
{
    int _unk0x00;
    unsigned char n04;                  // 0x04
    unsigned char _unk0x05;
    unsigned short _unk0x06;
};

static __forceinline void sub_00000001410006F0(void* a0, void* a1) { dbg_1410006F0::sub_00000001410006F0((dbg_1410006F0::Object_1410006F0*)a0, (dbg_1410006F0::Object_1410006F0_1*)a1); }

// 0x000000014009EB50
void* sub_000000014009EB50()
{
    Object_1403B98B0 tLocal1 = {};
    sub_00000001410006F0(&tLocal1, &tLocal1.n04);
    return (void*)(*(long long*)((char*)&tLocal1 + 0));
}
