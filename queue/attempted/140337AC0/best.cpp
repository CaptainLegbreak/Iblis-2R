// Builds one act of a game: allocates it with the game's seed and difficulty and the act's town level from the data
// tables, and for act II resets the quest-10 state and the act's animation, then scales the act's sky when its
// level data has no override.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct ActRecord_140337AC0
{
    int nTownLevel;                         // 0x00
    char pad04[0x8C - 0x04];
};

struct D2DataTablesStrc_140337AC0
{
    char unk0x00[0x100];
    ActRecord_140337AC0* pActRecords;       // 0x100
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc_140337AC0* pDataTables;   // 0x00
    void* pUnused;                             // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Game;

struct Quest
{
    int id;                                 // 0x00
    Game* game;                             // 0x08
    char pad10[0x22 - 0x10];
    bool started;                           // 0x22
    bool deferred;                          // 0x23
    char pad24[0x310 - 0x24];
    Quest* next;                            // 0x310
};

struct QuestList
{
    Quest* first;
};

struct Drlg_140337AC0
{
    char pad00[0x34];
    int nSkyOverride;                       // 0x34
};

struct Act_140337AC0
{
    void* p00;                              // 0x00
    Drlg_140337AC0* drlg;                   // 0x08
};

struct Game
{
    char pad000[0x104];
    unsigned char difficulty;               // 0x104
    char pad105;
    unsigned char version;                  // 0x106
    char pad107[0x12C - 0x107];
    int nSeed;                              // 0x12C
    char pad130[0x190 - 0x130];
    Act_140337AC0** acts;                   // 0x190
    char pad198[0x21D8 - 0x198];
    QuestList* quests;                      // 0x21D8
};

struct Owner29A4E0;
struct Source_14029A430;
Act_140337AC0* sub_000000014023BED0(uint8_t nVersion, uint8_t nAct, int nSeed, void* pMemPool, Game* pGame, uint8_t nDifficulty, int nTownLevel, unsigned long long n8, unsigned long long n9);   // 0x000000014023BED0
void sub_000000014029A4E0(unsigned char version, Owner29A4E0* owner);   // 0x000000014029A4E0
void sub_000000014029A430(unsigned char version, Source_14029A430* source, void* output, int, float scale, int);   // 0x000000014029A430

// 0x0000000140337AC0
void sub_0000000140337AC0(Game* pGame, uint8_t nAct)
{
    uint8_t nVersion = pGame->version;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    int nTownLevel = g_aDataTables[nVersion].pDataTables->pActRecords[nAct].nTownLevel;
    pGame->acts[nAct] = sub_000000014023BED0(nVersion, nAct, pGame->nSeed, nullptr, pGame, pGame->difficulty, nTownLevel, 0, 0);

    if (nAct == 1 && pGame->quests)
    {
        for (Quest* pQuest = pGame->quests->first; pQuest; pQuest = pQuest->next)
        {
            if (pQuest->id == 10)
            {
                if (pQuest->deferred == 1)
                {
                    sub_000000014029A4E0(pGame->version, (Owner29A4E0*)pGame->acts[1]);
                    pQuest->started = true;
                    pQuest->deferred = false;
                }
                break;
            }
        }
    }

    Act_140337AC0* pAct = pGame->acts[nAct];
    D2_ASSERT(pAct);
    if (nAct == 1 && pAct->drlg->nSkyOverride == 0)
        sub_000000014029A430(pGame->version, (Source_14029A430*)pAct, nullptr, 0, 0.5f, 0);
}
