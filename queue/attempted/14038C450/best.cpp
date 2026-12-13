#include "D2Assert.h"

struct Quest;
struct QuestList {
    Quest* first;
};
struct Game {
    unsigned char reserved[8664];
    QuestList* quests;
};
struct Quest {
    int id;
    Game* game;
    unsigned char reserved16;
    unsigned char active;
    unsigned char reserved18[2];
    unsigned char state;
    int nextQuestId;
    unsigned char reserved28[748];
    bool (*advance)(Quest*);
    Quest* next;
};
void QUESTS_StateDebug(Quest*, int); // 0x140367AF0

static inline Quest* FindQuest(Game* game, int id)
{
    QuestList* list = game->quests;
    D2_ASSERT(id >= 0);
    if (list) {
        for (Quest* entry = list->first; entry; entry = entry->next) {
            if (entry->id == id)
                return entry;
        }
    }
    return nullptr;
}

// 0x14038C450
bool QUESTS_AdvanceQuestChain(Quest* quest)
{
    if (quest->state < 4 && quest->active) {
        if (!quest->state)
            QUESTS_StateDebug(quest, 1);
        return true;
    }
    Quest* next = FindQuest(quest->game, quest->nextQuestId);
    if (!next)
        return false;
    return next->advance(next);
}
