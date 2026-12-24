#include "D2Assert.h"
struct D2GameStrc { char unk0x00[0x104]; unsigned char nDifficulty; };
struct QuestRecord { char unk0x00[0x36]; unsigned char flags; };
struct QuestFlags { QuestRecord* pRecord; };
struct D2PlayerDataStrc { char unk0x00[0x40]; QuestFlags* pQuestData[3]; };
struct D2UnitStrc { int dwUnitType; char unk0x04[0xC]; D2PlayerDataStrc* pPlayerData; };
struct D2InventoryStrc;
struct D2ItemStrc;
struct D2QuestEventStrc { unsigned char unk0x00; unsigned char unk0x01; };
struct D2QuestArgStrc { D2GameStrc* pGame; char unk0x08[0x10]; D2UnitStrc* pPlayer; };
struct D2Act4Quest1Strc { char unk0x00[4]; int nCount; };
struct D2QuestDataStrc { char unk0x00[0x2C]; D2Act4Quest1Strc ex; };

void sub_000000014031BC90(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x000000014031BC90
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
D2ItemStrc* sub_00000001402E4180(D2InventoryStrc* pInventory, int dwCode, unsigned char nSlot);   // 0x00000001402E4180

inline D2PlayerDataStrc* PlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType) { case 0: return pUnit->pPlayerData; }
    D2_ASSERT(false);
    return nullptr;
}

// For each difficulty where the quest record is flagged, takes away the Hellforge Hammer and the Mephisto soulstone;
// then counts one more if the player still has a hammer.
// 0x00000001403E9FC0
void sub_00000001403E9FC0(D2QuestDataStrc* pQuest, D2QuestArgStrc* pArgs)
{
    D2Act4Quest1Strc* pQuestDataEx = &pQuest->ex;

    for (int i = 0; i < 3; ++i)
    {
        D2QuestEventStrc tEvent, tEvent2;
        QuestFlags* pFlags = PlayerData(pArgs->pPlayer)->pQuestData[i];
        D2_ASSERT(pFlags);
        unsigned char flags = pFlags->pRecord->flags;
        if (flags & 1 ? true : (flags & 2) != 0)
        {
            tEvent.unk0x01 = 1;
            tEvent.unk0x00 = (unsigned char)i;
            sub_000000014031BC90(pArgs->pGame, pArgs->pPlayer, 0x20686668, &tEvent);
            tEvent2.unk0x01 = 1;
            tEvent2.unk0x00 = (unsigned char)i;
            sub_000000014031BC90(pArgs->pGame, pArgs->pPlayer, 0x2073736D, &tEvent2);
        }
    }
    unsigned char nDifficulty = pArgs->pGame->nDifficulty;
    D2InventoryStrc* pInventory = (D2InventoryStrc*)sub_0000000140236970((Unit_140236970*)pArgs->pPlayer);
    if (sub_00000001402E4180(pInventory, 0x20686668, nDifficulty))
        ++pQuestDataEx->nCount;
}
