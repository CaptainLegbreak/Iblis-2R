// The Debug build's source for this function (Iblis-2R-Debug 0x140F32560) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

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
namespace dbg_140F395A0 {
struct Object_140F395A0_1;
struct UNIT;
struct Object_140F395A0_1
{
    char _unk0x00[0x2];
    unsigned char n02;                      // 0x02
    unsigned char n03;                      // 0x03
    unsigned char n04;                      // 0x04
    char _unk0x05[0x1F];
    int n24;                                // 0x24
};

static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
struct D2GameStrc;
struct D2ActiveRoomStrc;
void* sub_00000001403DF370(D2GameStrc*, D2ActiveRoomStrc*, void*, int, int, int, int, int, short);   // 0x00000001403DF370
static __forceinline void* Call_sub_00000001403DF370(void* a0, void* a1, void* a2, int a3, int a4, unsigned short a5, unsigned short a6, int a7, unsigned short a8) { return (void*)sub_00000001403DF370((D2GameStrc*)a0, (D2ActiveRoomStrc*)a1, (void*)a2, a3, a4, (int)a5, (int)a6, a7, (short)a8); }

static __forceinline void sub_0000000140F395A0(void* pArg1, void* pArg2, Object_140F395A0_1* pArg3)
{
    pArg3->n04 = 1;
    UNIT* pLocal1 = (UNIT*)Call_sub_00000001403DF370(pArg1, pArg2, nullptr, 407, 1, 0, 0, 1, 0);
    if (pLocal1)
    {
        pArg3->n03 = 0;
        pArg3->n02 = 1;
        pArg3->n24 = UnitGetIdEx(pLocal1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\a3q3.cpp", 906);
    }
    pArg3->n04 = 0;
}

}
struct D2GameStrc;
struct D2QuestDataStrc;
struct Object_140F32560;
struct Object_140F32560_1;
struct Object_140F395A0;
struct UNIT;
struct Object_140F32560_1
{
    char _unk0x00[0x2];
    unsigned char n02;                      // 0x02
    unsigned char n03;                      // 0x03
    char _unk0x04[0x4];
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    char _unk0x10[0x8];
    unsigned char n18;                      // 0x18
};
struct Object_140F32560
{
    D2GameStrc* p00;                        // 0x00
    UNIT* p08;                              // 0x08
    void* p10;                              // 0x10
    char _unk0x18[0x10];
    int n28;                                // 0x28
    int n2C;                                // 0x2C
};
struct D2QuestDataStrc
{
    char _unk0x00[0x11];
    unsigned char bNotIntro;                // 0x11
    char _unk0x12[0xE];
    unsigned char n20;                      // 0x20
};

struct Unit;
void UNITS_ChangeAnimMode(Unit*, int);   // 0x0000000140238380
static __forceinline void Call_UNITS_ChangeAnimMode(UNIT* a0, int a1) { UNITS_ChangeAnimMode((Unit*)a0, a1); }
static __forceinline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* a0, int a1) { return (D2QuestDataStrc*)dbg_140D9F660::QUESTS_GetQuestData((dbg_140D9F660::D2GameStrc*)a0, a1); }
static __forceinline void sub_0000000140F395A0(void* a0, void* a1, Object_140F395A0* a2) { dbg_140F395A0::sub_0000000140F395A0((void*)a0, (void*)a1, (dbg_140F395A0::Object_140F395A0_1*)a2); }

// 0x00000001403F0510
void OBJECTS_InitFunction25_Gidbinn(Object_140F32560* pArg1)
{
    D2QuestDataStrc* pLocal1 = QUESTS_GetQuestData(pArg1->p00, 17);
    if (pLocal1)
    {
        if (pLocal1->bNotIntro)
        {
            Object_140F32560_1* pLocal2 = (Object_140F32560_1*)(&pLocal1->n20);
            pLocal2->n18 = 1;
            pLocal2->n08 = pArg1->n28;
            pLocal2->n0C = pArg1->n2C;
            if (pLocal2->n03 && !pLocal2->n02)
                sub_0000000140F395A0(pArg1->p00, pArg1->p10, (Object_140F395A0*)pLocal2);
            return;
        }
        else
            Call_UNITS_ChangeAnimMode(pArg1->p08, 2);
        return;
    }
    Call_UNITS_ChangeAnimMode(pArg1->p08, 2);
}
