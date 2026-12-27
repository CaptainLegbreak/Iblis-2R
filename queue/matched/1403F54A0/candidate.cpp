// The Debug build's source for this function (Iblis-2R-Debug 0x140F322B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140CA80A0 {
struct Object_140CA80A0;
struct Object_140CA80A0
{
    char _unk0x00[0x38];
    void* p38;                              // 0x38
};

static __forceinline void* sub_0000000140CA80A0(Object_140CA80A0* pArg1)
{
    pArg1->p38 = nullptr;
    return pArg1;
}

}
namespace dbg_140CA3EF0 {
struct Object_140CA80A0;
struct Object_140CA80A0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    short _unk0x32;
    int _unk0x34;
    void* _unk0x38[1];
};

struct D2UnitStrc;
struct D2UnkMonCreateStrc;
D2UnitStrc* sub_00000001403E3D80(D2UnkMonCreateStrc*);   // 0x00000001403E3D80
static __forceinline void* Call_sub_00000001403E3D80(void* a0) { return sub_00000001403E3D80((D2UnkMonCreateStrc*)a0); }
static __forceinline void* sub_0000000140CA80A0(Object_140CA80A0* a0) { return (void*)dbg_140CA80A0::sub_0000000140CA80A0((dbg_140CA80A0::Object_140CA80A0*)a0); }

static __forceinline void* sub_0000000140CA3EF0(void* pArg1, void* pArg2, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7, unsigned short nArg8)
{
    Object_140CA80A0 tLocal1;
    sub_0000000140CA80A0(&tLocal1);
    tLocal1.n20 = 0;
    tLocal1.n18 = nArg5;
    tLocal1.n1C = nArg6;
    tLocal1.p08 = pArg2;
    tLocal1.n2C = nArg7;
    tLocal1.p00 = pArg1;
    tLocal1.p10 = nullptr;
    tLocal1.n30 = nArg8;
    tLocal1.n24 = nArg3;
    tLocal1.n28 = nArg4;
    return Call_sub_00000001403E3D80(&tLocal1);
}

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
struct Object_140F322B0;
struct Object_140F322B0_1;
struct ROOM;
struct Object_140F322B0_1
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    char _unk0x02[0x2];
    int n04;                                // 0x04
    int n08;                                // 0x08
};
struct Object_140F322B0
{
    D2GameStrc* p00;                        // 0x00
    char _unk0x08[0x8];
    ROOM* p10;                              // 0x10
    char _unk0x18[0x10];
    int n28;                                // 0x28
    int n2C;                                // 0x2C
};
struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    unsigned char n20;                      // 0x20
};

struct D2ActiveRoomStrc;
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*, int, int);   // 0x0000000140255D60
static __forceinline ROOM* Call_COLLISION_GetRoomBySubTileCoordinates(ROOM* a0, int a1, int a2) { return (ROOM*)COLLISION_GetRoomBySubTileCoordinates((D2ActiveRoomStrc*)a0, a1, a2); }
static __forceinline void* sub_0000000140CA3EF0(void* a0, void* a1, int a2, int a3, int a4, int a5, int a6, unsigned short a7) { return dbg_140CA3EF0::sub_0000000140CA3EF0((void*)a0, (void*)a1, a2, a3, a4, a5, a6, (unsigned short)a7); }
static __forceinline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* a0, int a1) { return (D2QuestDataStrc*)dbg_140D9F660::QUESTS_GetQuestData((dbg_140D9F660::D2GameStrc*)a0, a1); }

// 0x00000001403F54A0
void OBJECTS_InitFunction43_DarkWanderer(Object_140F322B0* pArg1)
{
    D2QuestDataStrc* pLocal1 = QUESTS_GetQuestData(pArg1->p00, 28);
    if (pLocal1)
    {
        Object_140F322B0_1* pLocal2 = (Object_140F322B0_1*)(&pLocal1->n20);
        if (pLocal2->n01)
        {
            pLocal2->n04 = pArg1->n28 + 7;
            pLocal2->n08 = pArg1->n2C;
            ROOM* pLocal3 = Call_COLLISION_GetRoomBySubTileCoordinates(pArg1->p10, pLocal2->n04, pLocal2->n08);
            void* pLocal4 = sub_0000000140CA3EF0(pArg1->p00, pLocal3, pLocal2->n04, pLocal2->n08, 368, 1, -1, 0);
            if (pLocal4)
                pLocal2->n01 = 0;
        }
        pLocal2->n00 = 1;
    }
}
