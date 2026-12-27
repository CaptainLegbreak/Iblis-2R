// The Debug build's source for this function (Iblis-2R-Debug 0x140EA1820) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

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

    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwUnitId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_140D9F660 {
#define BC_ASSERT(...) ((void)0)
struct D2QuestDataStrc
{
    int nId;                                 // +0x000
    char _unk0x004[0x30C];
    D2QuestDataStrc* pNext;                  // +0x310
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pFirst;                 // +0x00
};

struct D2GameStrc
{
    char _unk0x0000[0x21D8];
    D2QuestInfoStrc* pQuestInfo;             // +0x21E0
};

static __forceinline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* ptGame, int nId)
{
    D2QuestInfoStrc* ptInfo = ptGame->pQuestInfo;
    if (nId < 0)
    {
        BC_ASSERT(nId >= 0);
        return 0;
    }
    if (!ptInfo)
        return 0;
    D2QuestDataStrc* ptQuest = ptInfo->pFirst;
    while (ptQuest)
    {
        if (ptQuest->nId == nId)
            return ptQuest;
        ptQuest = ptQuest->pNext;
    }
    return 0;
}
#undef BC_ASSERT
}
struct D2GameStrc;
struct D2QuestDataStrc;
struct Object_140EA1820;
struct Object_140EA1820_1;
struct UNIT;
struct Object_140EA1820_1
{
    char _unk0x00[0x6];
    unsigned char n06;                      // 0x06
    char _unk0x07[0x4];
    unsigned char n0B;                      // 0x0B
    char _unk0x0C[0x1];
    unsigned char n0D;                      // 0x0D
    char _unk0x0E[0x1A];
    int n28;                                // 0x28
};
struct Object_140EA1820
{
    D2GameStrc* p00;                        // 0x00
    UNIT* p08;                              // 0x08
};
struct D2QuestDataStrc
{
    char _unk0x00[0x11];
    unsigned char bNotIntro;                // 0x11
    char _unk0x12[0xE];
    unsigned char n20;                      // 0x20
};

static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
struct Unit;
void UNITS_ChangeAnimMode(Unit*, int);   // 0x0000000140238380
static __forceinline void Call_UNITS_ChangeAnimMode(UNIT* a0, int a1) { UNITS_ChangeAnimMode((Unit*)a0, a1); }
static __forceinline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* a0, int a1) { return (D2QuestDataStrc*)dbg_140D9F660::QUESTS_GetQuestData((dbg_140D9F660::D2GameStrc*)a0, a1); }

// 0x00000001403B9AF0
void sub_00000001403B9AF0(Object_140EA1820* pArg1)
{
    D2QuestDataStrc* pLocal1 = QUESTS_GetQuestData(pArg1->p00, 13);
    if (pLocal1)
    {
        Object_140EA1820_1* pLocal2 = (Object_140EA1820_1*)(&pLocal1->n20);
        pLocal2->n06 = 1;
        pLocal2->n28 = UnitGetIdEx(pArg1->p08, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\a2q6.cpp", 0x516);
        if (!pLocal1->bNotIntro)
        {
            Call_UNITS_ChangeAnimMode(pArg1->p08, 2);
            return;
        }
        if (pLocal2->n0B == 1)
            Call_UNITS_ChangeAnimMode(pArg1->p08, 2);
        else if (pLocal2->n0D == 1)
            Call_UNITS_ChangeAnimMode(pArg1->p08, 2);
        else
            Call_UNITS_ChangeAnimMode(pArg1->p08, 0);
        return;
    }
    Call_UNITS_ChangeAnimMode(pArg1->p08, 2);
}
