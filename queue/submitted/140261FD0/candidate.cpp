// The Debug build's source for this function (Iblis-2R-Debug 0x140AD4140) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
namespace dbg_140508DE0 {
struct Object_140508DE0;
struct Object_140508DE0_1;
struct Object_140508DE0_1
{
    float f00;                              // 0x00
    float f04;                              // 0x04
};
struct Object_140508DE0
{
    float f00;                              // 0x00
    float f04;                              // 0x04
};

static __forceinline float sub_0000000140508DE0(Object_140508DE0* pArg1, Object_140508DE0_1* pArg2)
{
    return pArg1->f00 * pArg2->f00 + pArg1->f04 * pArg2->f04;
}

}
namespace dbg_1409E8C20 {
#define _wassert(...) ((void)0)

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C20(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionX >> 16);
}
#undef _wassert
}
namespace dbg_1409E8C70 {
#define _wassert(...) ((void)0)

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C70(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionY >> 16);
}
#undef _wassert
}
struct Object_140508DE0;
struct Object_140508DE0_1;
struct Object_140AD4140;
struct Object_140AD4140_1;
struct Object_140AD4140_2;
struct Object_140AD4140_3;
struct Object_140AD4140_4;
struct Object_140AD4140_5;
struct Object_140AD4140_6;
#pragma pack(push, 1)
struct Object_140AD4140
{
    char _unk0x00[0x30];
    int n30;                            // 0x30
    char _unk0x34[0x5A];
    int n8E;                            // 0x8E
    int n92;                            // 0x92
    char _unk0x96[0x21E];
    unsigned char n2B4;                 // 0x2B4
};
#pragma pack(pop)
struct Object_140AD4140_1
{
    float f00;                          // 0x00
    float f04;                          // 0x04
};
struct Object_140AD4140_2
{
    unsigned short n00;                 // 0x00
    unsigned short n02;                 // 0x02
};
struct Object_140AD4140_3
{
    char _unk0x00[0x4];
    int a04[50];
    unsigned char nCC;                  // 0xCC
};
struct Object_140AD4140_4
{
    unsigned int n00;                   // 0x00
};
struct Object_140AD4140_5
{
    float f00;                          // 0x00
    float f04;                          // 0x04
};
struct Object_140AD4140_6
{
    int _unk0x00[1];
};

static __forceinline float sub_0000000140508DE0(Object_140508DE0* a0, Object_140508DE0_1* a1) { return dbg_140508DE0::sub_0000000140508DE0((dbg_140508DE0::Object_140508DE0*)a0, (dbg_140508DE0::Object_140508DE0_1*)a1); }
static __forceinline int sub_00000001409E8C20(void* a0) { return dbg_1409E8C20::sub_00000001409E8C20((void*)a0); }
static __forceinline int sub_00000001409E8C70(void* a0) { return dbg_1409E8C70::sub_00000001409E8C70((void*)a0); }
extern "C" void* memcpy(void*, const void*, unsigned long long);

// 0x0000000140261FD0
bool sub_0000000140261FD0(Object_140AD4140* pArg1)
{
    Object_140AD4140_3* pLocal1 = (Object_140AD4140_3*)(&pArg1->n2B4);
    Object_140AD4140_1 tLocal2;
    tLocal2.f00 = (float)pArg1->n8E;
    tLocal2.f04 = (float)pArg1->n92;
    Object_140AD4140_2 tLocal3;
    tLocal3.n00 = (unsigned short)sub_00000001409E8C20(pArg1);
    tLocal3.n02 = (unsigned short)sub_00000001409E8C70(pArg1);
    int nLocal4 = 0;
    nLocal4 = 0;
    for (; nLocal4 < pLocal1->nCC; ++nLocal4)
    {
        Object_140AD4140_4 tLocal5;
        tLocal5.n00 = pLocal1->a04[nLocal4];
        Object_140AD4140_5 tLocal6;
        tLocal6.f00 = (float)(*(unsigned short*)((char*)&tLocal5 + 0) - tLocal3.n00);
        tLocal6.f04 = (float)(*(unsigned short*)((char*)&tLocal5 + 2) - tLocal3.n02);
        if (sub_0000000140508DE0((Object_140508DE0*)(&tLocal6), (Object_140508DE0_1*)(&tLocal2)) >= 0.0f || pArg1->n30 < nLocal4)
        {
            break;
        }
    }
    if (nLocal4 > 0)
    {
        pLocal1->nCC = (unsigned char)(pLocal1->nCC - nLocal4);
        memcpy(pLocal1->a04, &((Object_140AD4140_6*)pLocal1)[nLocal4] + 1, (unsigned long long)(unsigned int)pLocal1->nCC << 2);
    }
    return nLocal4 ? true : false;
}
