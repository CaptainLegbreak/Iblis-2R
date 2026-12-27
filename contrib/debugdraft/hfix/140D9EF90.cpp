// Asks each quest of the player's act whether a non-player character has something to say.
#include "D2Assert.h"

struct D2ClientStrc;
// iblis: std:c++17
struct D2QuestStrc;
struct D2QuestHeadStrc;
struct UNIT;
typedef unsigned short WORD;
enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1
};
struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char gameVersion;              // 0x106
    char _unk0x107[0x20D1];
    D2QuestHeadStrc* pQuestHead;            // 0x21D8
};
struct D2QuestHeadStrc
{
    D2QuestStrc* pFirst;                    // 0x000
    char _unk0x008[0x4];
    int bPickedSet;                         // 0x00C
};
struct D2QuestStrc
{
    char _unk0x000[0x10];
    unsigned char nAct;                     // 0x010
    char _unk0x011[0x2EF];
    bool (*pActiveFilter)(D2QuestStrc*, unsigned short, UNIT*, void*, UNIT*);// 0x300
    char _unk0x308[0x8];
    D2QuestStrc* pNext;                     // 0x310
};
#pragma pack(push, 1)
struct D2QuestPacketStrc
{
    unsigned char nHeader;                  // 0x00
    unsigned char nAction;                  // 0x01
    int nUnitGUID;                          // 0x02
};
#pragma pack(pop)
int UnitGetType(UNIT*);   // 0x00000001409F3CD0
struct D2PlayerDataStrc;
D2PlayerDataStrc* UnitGetPlayerInfo(UNIT*);   // 0x00000001409F37A0

int UnitGetClassEx(UNIT*, const char*, int);   // 0x00000001409F3E10
int sub_000000014041E790(unsigned char, int, int);   // 0x000000014041E790
D2ClientStrc* UnitGetClient(UNIT*);   // 0x0000000140C99910
unsigned char ClientGetAct(D2ClientStrc*);   // 0x0000000140C837D0
// iblis: differs the records it takes are written out in this unit
void* sub_0000000140BC9360(void*, void*);   // 0x0000000140BC9360
// iblis: differs the records it takes are written out in this unit
int UnitGetIdEx(UNIT*, const char*, int);   // 0x00000001409F3D30
void sub_0000000140C77B90(void*, void*);   // 0x0000000140C77B90

// 0x0000000140D9EF90
int QUESTS_ActiveCycler(D2GameStrc* ptGame, UNIT* hPlayer, UNIT* hNPC)
{
#line 2165 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
    D2_ASSERT(UnitGetType(hPlayer) == (WORD)UNIT_PLAYER);
    D2_ASSERT(UnitGetType(hNPC) == (WORD)UNIT_MONSTER);
#line 2167 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
    unsigned short nNpcId = UnitGetClassEx(hNPC, __FILE__, __LINE__);
    if (!sub_000000014041E790(ptGame->gameVersion, UnitGetClassEx(hNPC, __FILE__, __LINE__), 9))
        return 0;
    D2QuestHeadStrc* pQuestHead = ptGame->pQuestHead;
#line 2173 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
    D2_ASSERT(pQuestHead->bPickedSet);
    D2ClientStrc* hClient = UnitGetClient(hPlayer);
    unsigned char nAct = ClientGetAct(hClient);
    D2QuestStrc* pQuest = pQuestHead->pFirst;
    while (pQuest)
    {
        if (nAct != pQuest->nAct)
        {
            pQuest = pQuest->pNext;
            continue;
        }
        if (pQuest->pActiveFilter)
        {
#line 2187 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
            D2_ASSERT(UnitGetPlayerInfo(hPlayer) != nullptr);
            void* hQuestRecord = sub_0000000140BC9360(ptGame, hPlayer);
#line 2189 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
            D2_ASSERT(hQuestRecord != nullptr);
            if (pQuest->pActiveFilter(pQuest, nNpcId, hPlayer, hQuestRecord, hNPC))
            {
                D2QuestPacketStrc tPacket;
                tPacket.nHeader = 138;
                tPacket.nAction = 1;
#line 2195 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
                tPacket.nUnitGUID = UnitGetIdEx(hNPC, __FILE__, __LINE__);
                sub_0000000140C77B90(UnitGetClient(hPlayer), &tPacket);
                return 1;
            }
        }
        else
        {
#line 2203 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
            D2_ASSERT(pQuest->pActiveFilter != nullptr);
        }
        pQuest = pQuest->pNext;
    }
    return 0;
}
