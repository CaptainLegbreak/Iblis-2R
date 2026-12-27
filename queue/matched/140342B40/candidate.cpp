// The Debug build's source for this function (Iblis-2R-Debug 0x140E15CC0) with the calls the Release build inlines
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
namespace dbg_1409F3E10 {
struct UNIT
{
    char _unk0x00[0x4];
    unsigned int dwClassId;                  // +0x04
};

static __forceinline unsigned int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
        return ~0u;
    return hUnit->dwClassId;
}

}
struct Object_140E15CC0;
struct Object_140E15CC0_1;
struct Object_140E15CC0_2;
struct UNIT;
struct Object_140E15CC0_2
{
    char _unk0x00[0x10];
    UNIT* p10;                              // 0x10
    void* p18;                              // 0x18
    char _unk0x20[0x8];
    void* p28;                              // 0x28
};
struct Object_140E15CC0_1
{
    char _unk0x00[0x10];
    unsigned char n10;                      // 0x10
};
struct Object_140E15CC0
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

extern int g_00000001499DE9E8[];   // 0x0000000141572688
static __forceinline int sub_00000001409A5180(void* a0, int a1, int a2) { return dbg_1409A5180::sub_00000001409A5180((void**)a0, a1, a2); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return (int)dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80*, Unit_1402C4E80*);   // 0x00000001402C4E80
static __forceinline void* Call_sub_00000001402C4E80(void* a0, void* a1) { return (void*)sub_00000001402C4E80((Owner_1402C4E80*)a0, (Unit_1402C4E80*)a1); }
struct D2QuestDataStrc;
struct D2TextHeaderStrc;
void QUESTS_InitScrollTextChain(D2QuestDataStrc*, D2TextHeaderStrc*, unsigned short, int);   // 0x000000014031AB20
static __forceinline void Call_QUESTS_InitScrollTextChain(void* a0, void* a1, short a2, int a3) { QUESTS_InitScrollTextChain((D2QuestDataStrc*)a0, (D2TextHeaderStrc*)a1, (unsigned short)a2, a3); }

// 0x0000000140342B40
void sub_0000000140342B40(Object_140E15CC0* pArg1, Object_140E15CC0_2* pArg2)
{
    Object_140E15CC0* pLocal1 = pArg1;
    Object_140E15CC0_1* pLocal2 = (Object_140E15CC0_1*)(&pLocal1->n20);
    void* pLocal3 = Call_sub_00000001402C4E80(pLocal1->p08, pArg2->p18);
    int nLocal4 = sub_00000001409A5180(pLocal3, pLocal1->n2F0, 0);
    short nLocal5 = UnitGetClassEx(pArg2->p10, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\a5q5.cpp", 461);
    if (!pLocal1->n11)
        return;
    if (nLocal4 != 0)
    {
        int nLocal6 = sub_00000001409A5180(pLocal3, pLocal1->n2F0, 13);
        switch (nLocal5)
        {
        case 511:
            if (!sub_00000001409A5180(pLocal3, pLocal1->n2F0, 5))
                Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 5);
            else if (nLocal6 != 0)
                Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 3);
            return;
        case 520:
            if (!sub_00000001409A5180(pLocal3, pLocal1->n2F0, 6))
                Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 5);
            else if (nLocal6 != 0)
                Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 3);
            return;
        case 512:
            if (!sub_00000001409A5180(pLocal3, pLocal1->n2F0, 7))
                Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 5);
            else if (nLocal6 != 0)
                Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 3);
            return;
        case 513:
            if (!sub_00000001409A5180(pLocal3, pLocal1->n2F0, 8))
                Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 5);
            else if (nLocal6 != 0)
                Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 3);
            return;
        case 515:
            if (!sub_00000001409A5180(pLocal3, pLocal1->n2F0, 9))
                Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 5);
            else if (nLocal6 != 0)
                Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 3);
            return;
        }
        return;
    }
    if (nLocal5 >= 537 && nLocal5 <= 539 && !pLocal2->n10)
        Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 4);
    int nLocal7 = g_00000001499DE9E8[(unsigned long long)(unsigned int)pLocal1->n14];
    if (nLocal7 != -1 && (unsigned long long)(long long)nLocal7 < 9)
        Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, nLocal7);
}
