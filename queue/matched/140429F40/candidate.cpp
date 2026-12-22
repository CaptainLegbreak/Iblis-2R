// Puts an object into mode 3 while quest 5 is still in its intro; quest 5's record must exist.
#include "D2Assert.h"
struct Unit {
    int type;
    int classId;
    int id;
    int mode;
};
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x11 - 0x04];
    unsigned char bNotIntro;                // 0x11
    char unk0x12[0x310 - 0x12];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct Event_140429F40
{
    D2GameStrc* pGame;                      // 0x00
    Unit* pUnit;                            // 0x08
};
void UNITS_ChangeAnimMode(Unit*, int); // 0x14027F320

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}

// 0x0000000140429F40
void sub_0000000140429F40(Event_140429F40* pEvent)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pEvent->pGame, 5);
    D2_ASSERT(pQuestData);
    if (!pQuestData->bNotIntro)
        UNITS_ChangeAnimMode(pEvent->pUnit, 3);
}
