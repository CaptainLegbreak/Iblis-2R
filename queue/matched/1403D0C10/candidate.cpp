// The Debug build's source for this function (Iblis-2R-Debug 0x140F1BCF0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_1409A5630 {
static __forceinline int sub_00000001409A5630(int nArg1, int nArg2)
{
    return nArg1 * 16 + nArg2;
}

}
namespace dbg_1419F3510 {

static __forceinline int sub_00000001419F3510(unsigned char* pArg1, int nArg2)
{
    return pArg1[nArg2 >> 3] & (1 << (nArg2 & 7));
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
namespace dbg_1409F3D30 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x8];
    int dwUnitId;                           // +0x08
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetIdEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("Invalid unit in UnitGetIdEx() called from FILE:%s  LINE:%d", szFile, nLine);
        return -1;
    }
    return hUnit->dwUnitId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("UnitGetClass() called with nullptr Unit from FILE:%s  LINE:%d\n", szFile, nLine);

        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_140F1B6B0 {
struct Object_140F1B6B0;
struct Object_140F1B6B0
{
    int an00[1];                            // 0x00
    char _unk0x04[0x2C];
    unsigned short n30;                     // 0x30
    char _unk0x32[0x2];
    int an34[1];                            // 0x34
    char _unk0x38[0x2C];
    unsigned short n64;                     // 0x64
};

static __forceinline int sub_0000000140F1B6B0(Object_140F1B6B0* pArg1, int nArg2, int nArg3)
{
    if (nArg3 != 0)
    {
        for (int nLocal1 = 0; nLocal1 < pArg1->n64; ++nLocal1)
        {
            if (pArg1->an34[nLocal1] == nArg2)
                return 1;
        }
        return 0;
    }
    for (int nLocal2 = 0; nLocal2 < pArg1->n30; ++nLocal2)
    {
        if (pArg1->an00[nLocal2] == nArg2)
            return 1;
    }
    return 0;
}

}
struct Object_140F1BCF0;
struct Object_140F1BCF0_1;
struct UNIT;
struct Object_140F1BCF0_1
{
    void* p00;                              // 0x00
    char _unk0x08[0x8];
    UNIT* p10;                              // 0x10
    UNIT* p18;                              // 0x18
    char _unk0x20[0x8];
    void* p28;                              // 0x28
};
struct Object_140F1BCF0
{
    char _unk0x00[0x11];
    unsigned char n11;                      // 0x11
    char _unk0x12[0x2];
    unsigned char n14;                      // 0x14
    char _unk0x15[0xB];
    unsigned char n20;                      // 0x20
};

extern int g_00000001415741F0[];   // 0x00000001415741F0
static __forceinline int sub_00000001409A5180(void* a0, int a1, int a2) { return dbg_1409A5180::sub_00000001409A5180((void**)a0, a1, a2); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80*, Unit_1402C4E80*);   // 0x00000001402C4E80
static __forceinline void* Call_sub_00000001402C4E80(void* a0, void* a1) { return (void*)sub_00000001402C4E80((Owner_1402C4E80*)a0, (Unit_1402C4E80*)a1); }
struct D2QuestDataStrc;
struct D2TextHeaderStrc;
void QUESTS_InitScrollTextChain(D2QuestDataStrc*, D2TextHeaderStrc*, unsigned short, int);   // 0x000000014031AB20
static __forceinline void Call_QUESTS_InitScrollTextChain(void* a0, void* a1, short a2, int a3) { QUESTS_InitScrollTextChain((D2QuestDataStrc*)a0, (D2TextHeaderStrc*)a1, (unsigned short)a2, a3); }
static __forceinline int sub_0000000140F1B6B0(void* a0, int a1, int a2) { return dbg_140F1B6B0::sub_0000000140F1B6B0((dbg_140F1B6B0::Object_140F1B6B0*)a0, a1, a2); }

// 0x00000001403D0C10
void sub_00000001403D0C10(Object_140F1BCF0* pArg1, Object_140F1BCF0_1* pArg2)
{
    Object_140F1BCF0* pLocal1 = pArg1;
    if (!pLocal1->n11)
        return;
    void* pLocal2 = Call_sub_00000001402C4E80(pArg2->p00, pArg2->p18);
    int nLocal3 = sub_00000001409A5180(pLocal2, 5, 0);
    int nLocal4 = sub_00000001409A5180(pLocal2, 5, 13);
    if (nLocal3 == 1 && nLocal4 == 0)
        return;
    void* pLocal7 = &pLocal1->n20;
    short nLocal5 = UnitGetClassEx(pArg2->p10, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\a1q5.cpp", 348);
    int nLocal6 = UnitGetIdEx(pArg2->p18, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\a1q5.cpp", 349);
    if (pLocal1->n14 >= 4 && !sub_0000000140F1B6B0(pLocal7, nLocal6, 1) && !sub_0000000140F1B6B0(pLocal7, nLocal6, 0))
        return;
    if (sub_0000000140F1B6B0(pLocal7, nLocal6, 1))
    {
        Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 2);
        return;
    }
    if (nLocal3 == 1 && nLocal4 == 1)
    {
        if (sub_0000000140F1B6B0(pLocal7, nLocal6, 0))
        {
            Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, 3);
            return;
        }
        return;
    }
    int nLocal8 = g_00000001415741F0[(unsigned long long)(unsigned int)pLocal1->n14];
    if (nLocal8 != -1 && (unsigned long long)(long long)nLocal8 < 5)
        Call_QUESTS_InitScrollTextChain(pLocal1, pArg2->p28, nLocal5, nLocal8);
}
