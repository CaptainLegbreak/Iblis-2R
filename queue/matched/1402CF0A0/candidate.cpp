// The Debug build's source for this function (Iblis-2R-Debug 0x140C6C380) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_1409F5D10 {
#define BC_ASSERT(...) ((void)0)
struct D2SkillListStrc;

struct UNIT
{
    unsigned char pad0[0x100];
    D2SkillListStrc* pSkills;
};

static __forceinline D2SkillListStrc* UNITS_GetSkillList(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return hUnit->pSkills;
}
#undef BC_ASSERT
}
namespace dbg_1409DDA70 {
#define BC_ASSERT(...) ((void)0)
struct D2SkillListStrc;
struct Object_1409DDA70;
struct UNIT;
struct Object_1409DDA70
{
    short* p00;                             // 0x00
    Object_1409DDA70* p08;                  // 0x08
    char _unk0x10[0x3C];
    unsigned int n4C;                                // 0x4C
};
struct D2SkillListStrc
{
    Object_1409DDA70* p00;                  // 0x00
};

static __forceinline D2SkillListStrc* UNITS_GetSkillList(UNIT* a0) { return (D2SkillListStrc*)dbg_1409F5D10::UNITS_GetSkillList((dbg_1409F5D10::UNIT*)a0); }

static __forceinline void* sub_00000001409DDA70(UNIT* pArg1, int nArg2, int nArg3)
{
    D2SkillListStrc* ptInfo = UNITS_GetSkillList(pArg1);
    BC_ASSERT(ptInfo);
    if (!ptInfo)
        return nullptr;
    Object_1409DDA70* pLocal1 = ptInfo->p00;
    if (!pLocal1)
        return nullptr;
    while (pLocal1)
    {
        if (*pLocal1->p00 == nArg2 && pLocal1->n4C == nArg3)
            return pLocal1;
        pLocal1 = pLocal1->p08;
    }
    return nullptr;
}
#undef BC_ASSERT
}
namespace dbg_1409D4A50 {
struct UNIT;

static __forceinline void* sub_00000001409DDA70(UNIT* a0, int a1, int a2) { return (void*)dbg_1409DDA70::sub_00000001409DDA70((dbg_1409DDA70::UNIT*)a0, a1, a2); }

static __forceinline void* sub_00000001409D4A50(UNIT* pUnit, int nArg1, int nArg2)
{
    return (void*)sub_00000001409DDA70(pUnit, nArg1, nArg2);
}

}
namespace dbg_1409D7780 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1409D7780;
struct Object_1409D7780
{
    char _unk0x00[0x48];
    int n48;                            // 0x48
};

static __forceinline int sub_00000001409D7780(void* pArg1)
{
    Object_1409D7780* ptSkill = (Object_1409D7780*)pArg1;
    D2_ASSERT(ptSkill);
    return ptSkill->n48;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409D77E0 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409D77E0;
struct Object_1409D77E0
{
    char _unk0x00[0x48];
    int n48;                                // 0x48
};

static __forceinline void sub_00000001409D77E0(Object_1409D77E0* pArg1, int nArg2)
{
    Object_1409D77E0* ptSkill = pArg1;
    D2_ASSERT(ptSkill);
    ptSkill->n48 = nArg2;
}
#undef BC_ASSERT
}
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
namespace dbg_1409F37A0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2PlayerDataStrc;
enum D2UnitType { UNIT_PLAYER = 0 };
struct UNIT
{
    D2UnitType dwUnitType;
    unsigned char padding[0x10 - sizeof(int)];
    D2PlayerDataStrc* pMonsterData;
};
static __forceinline D2PlayerDataStrc* UnitGetPlayerInfo(UNIT* ptUnit)
{
    UNIT* pUnit = ptUnit;
    D2_ASSERT(pUnit);
    BC_ASSERT_TEXT(pUnit->dwUnitType == UNIT_PLAYER, "ptUnit->eType == UNIT_PLAYER");
    return pUnit->pMonsterData;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140C99910 {
struct UNIT;
struct D2ClientStrc;

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                           // +0xF0
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline D2PlayerDataStrc* UnitGetPlayerInfo(UNIT* a0) { return (D2PlayerDataStrc*)dbg_1409F37A0::UnitGetPlayerInfo((dbg_1409F37A0::UNIT*)a0); }

static __forceinline D2ClientStrc* UnitGetClient(UNIT* pPlayer)
{
    if (!pPlayer || UnitGetType(pPlayer) != 0)
        return nullptr;
    D2PlayerDataStrc* pData = UnitGetPlayerInfo(pPlayer);
    return pData->pClient;
}

}
#define BC_ASSERT(...) ((void)0)
struct D2ClientStrc;
struct UNIT;

static __forceinline void* sub_00000001409D4A50(void* a0, int a1, int a2) { return (void*)dbg_1409D4A50::sub_00000001409D4A50((dbg_1409D4A50::UNIT*)a0, a1, a2); }
static __forceinline int sub_00000001409D7780(void* a0) { return dbg_1409D7780::sub_00000001409D7780((void*)a0); }
static __forceinline void sub_00000001409D77E0(void* a0, int a1) { dbg_1409D77E0::sub_00000001409D77E0((dbg_1409D77E0::Object_1409D77E0*)a0, a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
int sub_00000001402CEF80(void*);   // 0x00000001402CEF80
struct Client_140310F30;
void sub_0000000140310F30(Client_140310F30*, unsigned char, int, short, unsigned char);   // 0x0000000140310F30
static __forceinline void Call_sub_0000000140310F30(void* a0, unsigned char a1, int a2, unsigned short a3, unsigned char a4) { sub_0000000140310F30((Client_140310F30*)a0, (unsigned char)a1, a2, (short)a3, (unsigned char)a4); }
static __forceinline D2ClientStrc* UnitGetClient(UNIT* a0) { return (D2ClientStrc*)dbg_140C99910::UnitGetClient((dbg_140C99910::UNIT*)a0); }

// 0x00000001402CF0A0
void sub_00000001402CF0A0(UNIT* hUnit, void* hItem, int nArg3)
{
    D2_ASSERT(hUnit);
    D2_ASSERT(hItem);
    int nLocal1 = sub_00000001402CEF80(hItem);
    if (nLocal1 != -1)
    {
        void* pLocal2 = sub_00000001409D4A50(hUnit, nLocal1, -1);
        if (pLocal2)
        {
            int nLocal3 = sub_00000001409D7780(pLocal2) + nArg3;
            sub_00000001409D77E0(pLocal2, nLocal3);
            int nLocal4 = UnitGetIdEx(hUnit, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Items\\ItemMode.cpp", 537);
            unsigned char nLocal5 = UnitGetType(hUnit);
            D2ClientStrc* pLocal6 = UnitGetClient(hUnit);
            Call_sub_0000000140310F30(pLocal6, nLocal5, nLocal4, (unsigned short)nLocal1, (unsigned char)nLocal3);
        }
    }
}
