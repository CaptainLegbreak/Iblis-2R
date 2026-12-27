// The Debug build's source for this function (Iblis-2R-Debug 0x140C9DA60) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1409F3CD0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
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
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwUnitId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_140B95BA0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MONSTER = 1,
};
struct D2AiControlStrc;
struct Object_140B95BA0;
struct UNIT;
struct Object_140B95BA0
{
    char _unk0x00[0x30];
    void* p30;                              // 0x30
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140B95BA0* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* hUnit)
{
    BC_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
    if (!hUnit || UnitGetType(hUnit) != 1)
        return nullptr;
    UNIT* pLocal1 = hUnit;
    BC_ASSERT_TEXT(pLocal1->pMonsterData, "ptUnit->uTypeData.ptMonsterInfo");
    if (!pLocal1->pMonsterData)
        return nullptr;
    BC_ASSERT_TEXT(pLocal1->pMonsterData->p30, "ptUnit->uTypeData.ptMonsterInfo->tUser.tServer.hAi");
    return (D2AiControlStrc*)pLocal1->pMonsterData->p30;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140CC4520 {
struct D2AiControlStrc;
struct UNIT;
struct D2AiControlStrc
{
    char _unk0x00[0x60];
    void* p60;                              // 0x60
    int n68;                                // 0x68
    int n6C;                                // 0x6C
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* a0) { return (D2AiControlStrc*)dbg_140B95BA0::CMNACCESS_GetMonsterUnk30((dbg_140B95BA0::UNIT*)a0); }

static __forceinline void sub_0000000140CC4520(UNIT* pArg1, int* pArg2, int* pArg3)
{
    if (UnitGetType(pArg1) != 1)
    {
        *pArg2 = -1;
        return;
    }
    D2AiControlStrc* pLocal1 = CMNACCESS_GetMonsterUnk30(pArg1);
    if (!pLocal1->p60)
    {
        *pArg2 = -1;
        return;
    }
    *pArg2 = pLocal1->n68;
    *pArg3 = pLocal1->n6C;
}

}
struct D2SkillsTxt;
struct Object_140C9DA60;
struct UNIT;
struct Object_140C9DA60
{
    char _unk0x00[0x106];
    unsigned char n106;                     // 0x106
};
struct D2SkillsTxt
{
    char _unk0x00[0x24];
    unsigned char an24[1];                  // 0x24
};

extern int g_dwBitMasks[];   // 0x0000000141578EC0
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)sub_0000000140067390((unsigned char)a0, a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline void sub_0000000140CC4520(void* a0, void* a1, void* a2) { dbg_140CC4520::sub_0000000140CC4520((dbg_140CC4520::UNIT*)a0, (int*)a1, (int*)a2); }

// 0x000000014032E560
int sub_000000014032E560(Object_140C9DA60* pArg1, UNIT* pArg2, UNIT* pArg3, int nArg4)
{
    if (!pArg2 || !pArg3)
        return 0;
    if (UnitGetType(pArg2) && UnitGetType(pArg3) != 1)
        return 0;
    D2SkillsTxt* pLocal1 = (D2SkillsTxt*)Call_sub_0000000140067390(pArg1->n106, nArg4);
    if (!pLocal1 || !(pLocal1->an24[3] & 0x2))
        return 0;
    int nLocal2;
    int nLocal3;
    sub_0000000140CC4520(pArg3, &nLocal2, &nLocal3);
    if (nLocal3 != 0 || nLocal2 != UnitGetIdEx(pArg2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Unit\\SUnit.cpp", 0xB18))
        return 0;
    return 1;
}
