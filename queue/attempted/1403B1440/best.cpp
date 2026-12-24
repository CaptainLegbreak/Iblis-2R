#include "D2Assert.h"
struct D2GameStrc;
struct Record_1403B1440
{
    char unk0x00[0x12];
    unsigned char nFlags;                   // 0x12
};
struct D2PlayerDataStrc
{
    char unk0x00[0x40];
    Record_1403B1440** pQuestRecords[3];    // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
struct Args_1403B1440
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10];
    D2UnitStrc* pPlayer;                    // 0x18
};
struct D2QuestEventStrc
{
    unsigned char unk0x00;                  // 0x00
    unsigned char unk0x01;                  // 0x01
};
void sub_000000014031BC90(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x000000014031BC90

// For each difficulty whose quest record does not have bit 0x20 set, sends the player the ' ssa' quest event.
// 0x00000001403B1440
void sub_00000001403B1440(void* pUnused, Args_1403B1440* pArgs)
{
    for (int i = 0; i < 3; ++i)
    {
        D2UnitStrc* pPlayer = pArgs->pPlayer;
        D2_ASSERT(pPlayer);
        D2_ASSERT(pPlayer->dwUnitType == 0);
        Record_1403B1440** ppRecord = pPlayer->pPlayerData->pQuestRecords[i];
        D2_ASSERT(ppRecord);
        if (!((*ppRecord)->nFlags & 0x20))
        {
            D2QuestEventStrc tEvent;
            tEvent.unk0x01 = 1;
            tEvent.unk0x00 = (unsigned char)i;
            sub_000000014031BC90(pArgs->pGame, pPlayer, ' ssa', &tEvent);
        }
    }
}
