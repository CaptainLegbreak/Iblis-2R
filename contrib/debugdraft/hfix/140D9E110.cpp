// Picks a game's quests when its first player comes, and tells each new player how they stand.
#include "D2Assert.h"

struct D2ClientStrc;
// iblis: std:c++17
struct D2QuestDataStrc;
struct D2QuestHeadStrc;
struct UNIT;
struct D2GameStrc;
struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char gameVersion;              // 0x106
    char _unk0x107[0x20D1];
    D2QuestHeadStrc* pQuestHead;            // 0x21D8
};
struct D2QuestHeadStrc
{
    D2QuestDataStrc* pFirst;                // 0x000
    char _unk0x008[0x4];
    int bPickedSet;                         // 0x00C
    void* hQuestRecord;                     // 0x010
};
struct D2QuestArgStrc
{
    D2GameStrc* ptGame;                     // 0x000
    int nEvent;                             // 0x008
    char _unk0x00C[0xC];
    UNIT* hPlayer;                          // 0x018
    char _unk0x020[0x18];
};
struct D2QuestDataStrc
{
    char _unk0x000[0x11];
    unsigned char bNotIntro;                // 0x011
    char _unk0x012[0x25E];
    void (*apfnCallbacks[15])(D2QuestDataStrc*, D2QuestArgStrc*);// 0x270
    char _unk0x2E8[0x20];
    void (*pfnStatus)(D2QuestDataStrc*);    // 0x308
    D2QuestDataStrc* pNext;                 // 0x310
};
struct D2QuestInitStrc
{
    void* pfnInit;                          // 0x000
    unsigned char bAct;                     // 0x008
    char _unk0x009[0x7];
    unsigned char bNotRandom;               // 0x010
    char _unk0x011[0x3];
    int nQuest;                             // 0x014
    int nQuestFlag;                         // 0x018
    char _unk0x01C[0x4];
};
extern D2QuestInitStrc sgQuestInit[];   // 0x00000001499D8730
// iblis: differs the records it takes are written out in this unit
extern int g_00000001499D8BD0;   // 0x00000001499D8BD0
extern bool g_00000001499D8720;   // 0x00000001499D8720
int DataTablesGetNumActs(unsigned char nVersion);   // 0x00000001409ABEB0
// iblis: differs the records it takes are written out in this unit
struct D2QuestCountsStrc
{
    char _unk0x00[0x30];

    D2QuestCountsStrc();   // 0x0000000140944F50
    ~D2QuestCountsStrc();   // 0x0000000140947960
    void resize(unsigned long long nSize, const int& nValue);   // 0x0000000140ACE690
    int& operator[](unsigned long long nIndex);   // 0x0000000140597370
};
struct D2QuestIntroPacketStrc
{
    unsigned char nHeader;                  // 0x00
    unsigned char abNotIntro[37];           // 0x01
};
struct D2QuestPacketStrc
{
    unsigned char nHeader;                  // 0x00
    unsigned char nAction;                  // 0x01
};

void* sub_0000000140BC9360(void*, void*);   // 0x0000000140BC9360
// iblis: differs the records it takes are written out in this unit
int DataTablesGetNumActs(unsigned char);   // 0x00000001409ABEB0
// iblis: differs the records it takes are written out in this unit
int sub_00000001409A5180(void*, int, int);   // 0x00000001409A5180
// iblis: differs the records it takes are written out in this unit
void sub_0000000140DA20F0(void*, int);   // 0x0000000140DA20F0
// iblis: differs the records it takes are written out in this unit
void sub_00000001409A5220(void*, int, int);   // 0x00000001409A5220
// iblis: differs the records it takes are written out in this unit
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc*, int);   // 0x0000000140D9F660
D2ClientStrc* UnitGetClient(UNIT*);   // 0x0000000140C99910
void sub_0000000140C78E70(void*, void*);   // 0x0000000140C78E70
// iblis: differs the records it takes are written out in this unit
void QUESTS_UpdatePlayerFlags(void*, void*);   // 0x0000000140DA0FE0
// iblis: differs the records it takes are written out in this unit
void sub_0000000140D9CCB0(void*, void*);   // 0x0000000140D9CCB0
// iblis: differs the records it takes are written out in this unit
bool sub_0000000140F13720(void*);   // 0x0000000140F13720
// iblis: differs the records it takes are written out in this unit
void sub_0000000140C77B60(void*, void*);   // 0x0000000140C77B60
// iblis: differs the records it takes are written out in this unit

// 0x0000000140D9E110
void QUESTS_PlayerJoinedGame(D2GameStrc* ptGame, UNIT* hPlayer, int bNoPick)
{
    int Index;
    D2QuestHeadStrc* pQuestHead = ptGame->pQuestHead;
    if (!pQuestHead->bPickedSet)
    {
        void* hQuestRecord = sub_0000000140BC9360(ptGame, hPlayer);
        D2QuestCountsStrc tCounts;
        tCounts.resize(DataTablesGetNumActs(ptGame->gameVersion), 0);
        pQuestHead->bPickedSet = 1;
        if (!bNoPick)
        {
            if (g_00000001499D8720)
            {
                for (Index = 0; Index < g_00000001499D8BD0; ++Index)
                {
                    if (sgQuestInit[Index].bAct < DataTablesGetNumActs(ptGame->gameVersion))
                    {
                        if (!sgQuestInit[Index].bNotRandom && (sub_00000001409A5180(hQuestRecord, sgQuestInit[Index].nQuestFlag, 0) || sub_00000001409A5180(hQuestRecord, sgQuestInit[Index].nQuestFlag, 15)))
                        {
                            sub_0000000140DA20F0(ptGame, sgQuestInit[Index].nQuest);
                            ++tCounts[sgQuestInit[Index].bAct];
                            sub_00000001409A5220(pQuestHead->hQuestRecord, sgQuestInit[Index].nQuestFlag, 15);
                        }
                    }
                    else
                    {
#line 1590 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
                        D2_ASSERT(sgQuestInit[Index].bAct < DataTablesGetNumActs(ptGame->gameVersion));
                    }
                }
            }
            D2QuestDataStrc* pQuest = pQuestHead->pFirst;
            while (pQuest)
            {
                if (pQuest->apfnCallbacks[13])
                {
                    D2QuestArgStrc tArgs;
                    tArgs.ptGame = ptGame;
                    tArgs.nEvent = 13;
                    tArgs.hPlayer = hPlayer;
                    pQuest->apfnCallbacks[13](pQuest, &tArgs);
                }
                pQuest = pQuest->pNext;
            }
        }
        D2QuestDataStrc* pQuestInfo;
        pQuestInfo = QUESTS_GetQuestData(ptGame, 1);
        pQuestInfo->pfnStatus(pQuestInfo);
        pQuestInfo = QUESTS_GetQuestData(ptGame, 8);
        pQuestInfo->pfnStatus(pQuestInfo);
        pQuestInfo = QUESTS_GetQuestData(ptGame, 18);
        pQuestInfo->pfnStatus(pQuestInfo);
        pQuestInfo = QUESTS_GetQuestData(ptGame, 22);
        pQuestInfo->pfnStatus(pQuestInfo);
        pQuestInfo = QUESTS_GetQuestData(ptGame, 31);
        pQuestInfo->pfnStatus(pQuestInfo);
    }
    else
    {
        D2QuestDataStrc* pQuest = pQuestHead->pFirst;
        while (pQuest)
        {
            if (pQuest->apfnCallbacks[14])
            {
                D2QuestArgStrc tArgs;
                tArgs.ptGame = ptGame;
                tArgs.nEvent = 14;
                tArgs.hPlayer = hPlayer;
                pQuest->apfnCallbacks[14](pQuest, &tArgs);
            }
            pQuest = pQuest->pNext;
        }
    }
    D2QuestIntroPacketStrc tIntro;
    tIntro.nHeader = 94;
    for (Index = 0; Index < g_00000001499D8BD0; ++Index)
    {
        D2QuestDataStrc* pQuestInfo = QUESTS_GetQuestData(ptGame, sgQuestInit[Index].nQuest);
        if (pQuestInfo)
        {
            tIntro.abNotIntro[Index] = pQuestInfo->bNotIntro;
        }
        else
        {
#line 1650 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Quests\\Quests.cpp"
            D2_ASSERT(pQuestInfo != nullptr);
            tIntro.abNotIntro[Index] = 0;
        }
    }
    D2ClientStrc* hClient = UnitGetClient(hPlayer);
    sub_0000000140C78E70(hClient, &tIntro);
    QUESTS_UpdatePlayerFlags(ptGame, hPlayer);
    sub_0000000140D9CCB0(ptGame, hClient);
    D2QuestDataStrc* pDenOfEvil = QUESTS_GetQuestData(ptGame, 1);
    if (pDenOfEvil && sub_0000000140F13720(pDenOfEvil))
    {
        D2QuestPacketStrc tPacket;
        tPacket.nHeader = 137;
        tPacket.nAction = 0;
        sub_0000000140C77B60(hClient, &tPacket);
    }
}
