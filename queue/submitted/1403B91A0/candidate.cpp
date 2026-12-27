// The Debug build's source for this function (Iblis-2R-Debug 0x140EAD110) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_1409A5630 {
static __forceinline int sub_00000001409A5630(int nArg1, int nArg2)
{
    return nArg1 * 16 + nArg2;
}

}
namespace dbg_1419F3510 {
static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0

static __forceinline int sub_00000001419F3510(unsigned char* pArg1, int nArg2)
{
    return pArg1[nArg2 >> 3] & ((unsigned int*)g_dwBitMasks)[nArg2 & 7];
}

}
namespace dbg_1409A5180 {
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_00000001409A5630(int a0, int a1) { return dbg_1409A5630::sub_00000001409A5630(a0, a1); }
static __forceinline int sub_00000001419F3510(unsigned char* a0, int a1) { return dbg_1419F3510::sub_00000001419F3510((unsigned char*)a0, a1); }

static __forceinline int sub_00000001409A5180(void** hQuestRecord, int nArg2, int nArg3)
{
    D2_ASSERT(hQuestRecord != nullptr);
    void** pLocal1 = hQuestRecord;
    int nLocal2 = sub_00000001409A5630(nArg2, nArg3);
    void* pLocal3 = *pLocal1;
    return sub_00000001419F3510((unsigned char*)pLocal3, nLocal2) ? 1 : 0;
}
#undef BC_ASSERT
}
struct Object_140EAD110;
struct Object_140EAD110_1;
struct Object_140EAD110_1
{
    char _unk0x00[0x1];
    unsigned char n01;                      // 0x01
    char _unk0x02[0xD];
    unsigned char n0F;                      // 0x0F
};
struct Object_140EAD110
{
    char _unk0x00[0x11];
    unsigned char n11;                      // 0x11
    char _unk0x12[0x2];
    unsigned char n14;                      // 0x14
    char _unk0x15[0xB];
    unsigned char n20;                      // 0x20
};

static __forceinline int sub_00000001409A5180(void* a0, int a1, int a2) { return dbg_1409A5180::sub_00000001409A5180((void**)a0, a1, a2); }

// 0x00000001403B91A0
bool ACT2Q6_ActiveFilterCallback(Object_140EAD110* pArg1, short nArg2, void* pArg3, void* pArg4)
{
    if (nArg2 == 201)
    {
        if (sub_00000001409A5180(pArg4, 14, 0) == 1)
            return false;
        if (pArg1->n14 == 1 && !sub_00000001409A5180(pArg4, 14, 3) && !sub_00000001409A5180(pArg4, 14, 4))
            return true;
        else if (sub_00000001409A5180(pArg4, 14, 3) == 1)
            return true;
    }
    else if (nArg2 == 210)
    {
        if (sub_00000001409A5180(pArg4, 14, 4) == 1)
            return true;
    }
    else if (nArg2 == 251)
    {
        Object_140EAD110_1* pLocal1 = (Object_140EAD110_1*)(&pArg1->n20);
        if (pArg1->n11 == 1 && pLocal1->n01 == 1 && !pLocal1->n0F)
            return true;
    }
    else if (sub_00000001409A5180(pArg4, 14, 13))
    {
        if (nArg2 == 176 && !sub_00000001409A5180(pArg4, 14, 6))
            return true;
        if (nArg2 == 175 && !sub_00000001409A5180(pArg4, 14, 7))
            return true;
        if (nArg2 == 177 && !sub_00000001409A5180(pArg4, 14, 8))
            return true;
        if (nArg2 == 202 && !sub_00000001409A5180(pArg4, 14, 9))
            return true;
        if (nArg2 == 244 && !sub_00000001409A5180(pArg4, 14, 10))
            return true;
        if (nArg2 == 178 && !sub_00000001409A5180(pArg4, 14, 11))
            return true;
    }
    return false;
}
