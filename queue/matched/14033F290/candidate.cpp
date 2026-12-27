// The Debug build's source for this function (Iblis-2R-Debug 0x140E12F50) with the calls the Release build inlines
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
namespace dbg_140C08760 {
struct D2InventoryStrc;
struct Object_1409F4B40;
struct Object_140C08760;
struct Object_140C08760
{
    char _unk0x00[0x104];
    unsigned char n104;                 // 0x104
};

struct Unit;
void* sub_0000000140236970(Unit*);   // 0x0000000140236970
static __forceinline void* Call_sub_0000000140236970(Object_1409F4B40* a0, void* a1, int a2) { return (void*)sub_0000000140236970((Unit*)a0); }
struct Unit;
struct Inventory;
Unit* ITEMS_FindQuestItemInInventory(Inventory*, unsigned int, unsigned char);   // 0x00000001402E4180
static __forceinline void* Call_ITEMS_FindQuestItemInInventory(D2InventoryStrc* a0, int a1, unsigned char a2) { return (void*)ITEMS_FindQuestItemInInventory((Inventory*)a0, (unsigned int)a1, (unsigned char)a2); }

static __forceinline void* sub_0000000140C08760(Object_140C08760* pArg1, void* pArg2, int nArg3)
{
    unsigned char nLocal1 = pArg1->n104;
    void* pLocal2 = Call_sub_0000000140236970((Object_1409F4B40*)pArg2, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\Items.cpp", 0xC9D);
    return Call_ITEMS_FindQuestItemInInventory((D2InventoryStrc*)pLocal2, nArg3, nLocal1);
}

}
struct Object_140E12F50;
struct Object_140E12F50_1;
struct Object_140E12F50_2;
struct Object_140E12F50_2
{
    char _unk0x00[0xD8];
    int nD8;                                // 0xD8
};
struct Object_140E12F50_1
{
    Object_140E12F50_2* p00;                // 0x00
    void* _unk0x08[1];
};
struct Object_140E12F50
{
    char _unk0x00[0x8];
    void* p08;                              // 0x08
    char _unk0x10[0x1];
    unsigned char n11;                      // 0x11
    char _unk0x12[0x2];
    unsigned char n14;                      // 0x14
    char _unk0x15[0xB];
    unsigned char n20;                      // 0x20
    char _unk0x21[0x2CF];
    int n2F0;                               // 0x2F0
};

static __forceinline int sub_00000001409A5180(void* a0, int a1, int a2) { return dbg_1409A5180::sub_00000001409A5180((void**)a0, a1, a2); }
static __forceinline void* sub_0000000140C08760(void* a0, void* a1, int a2) { return (void*)dbg_140C08760::sub_0000000140C08760((dbg_140C08760::Object_140C08760*)a0, (void*)a1, a2); }

// 0x000000014033F290
bool ACT5Q3_ActiveFilterCallback(Object_140E12F50* pArg1, short nArg2, void* pArg3, void* pArg4)
{
    if (nArg2 == 513)
    {
        if (sub_00000001409A5180(pArg4, pArg1->n2F0, 1) && !sub_00000001409A5180(pArg4, 37, 8))
            return true;
        if (!sub_00000001409A5180(pArg4, pArg1->n2F0, 0) && !sub_00000001409A5180(pArg4, pArg1->n2F0, 1))
        {
            if (pArg1->n14 == 1)
                return true;
            Object_140E12F50_1 tLocal1;
            if (pArg1->n14 == 4 && (tLocal1.p00 = (Object_140E12F50_2*)(&pArg1->n20))->nD8 == 0)
                return true;
            return false;
        }
    }
    if (nArg2 == 527 && pArg1->n11 && pArg1->n14 < 5 && !sub_0000000140C08760(pArg1->p08, pArg3, 0x20656369))
        return true;
    if (nArg2 == 512 && sub_00000001409A5180(pArg4, pArg1->n2F0, 1) && !sub_00000001409A5180(pArg4, 37, 9))
        return true;
    return false;
}
