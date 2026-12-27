// The Debug build's source for this function (Iblis-2R-Debug 0x140F1A5F0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "D2Assert.h"
namespace dbg_140DA1040 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140DA1040;
struct Object_140DA1040_1;
struct Object_140DA1040
{
    char _unk0x00[0x21D8];
    void* p21E0;                        // 0x21D8
};
struct Object_140DA1040_1
{
    char _unk0x00[0x24];
    unsigned char n24;                  // 0x24
};

static __forceinline void* QUESTS_GetGlobalSeed(Object_140DA1040* pArg1)
{
    Object_140DA1040_1* pQuestHead = (Object_140DA1040_1*)pArg1->p21E0;
    if (pQuestHead)
    {
        return &pQuestHead->n24;
    }
    D2_ASSERT(pQuestHead);
    return 0;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1403A9280 {
struct Object_1403A9280;
struct Object_1403A9280
{
    unsigned int n00;                   // 0x00
    unsigned int n04;                   // 0x04
    int n08;                            // 0x08
};

static __forceinline unsigned int SEED_RollRandomNumber(Object_1403A9280* pArg1)
{
    unsigned long long pLocal1 = ((unsigned long long)pArg1->n00 * 0x6AC690C5 + (unsigned long long)pArg1->n04);
    pArg1->n04 = *(unsigned int*)((char*)&pLocal1 + 4);
    pArg1->n00 = *(unsigned int*)((char*)&pLocal1 + 0);
    return pArg1->n00;
}

}
namespace dbg_14065B080 {
struct D2SeedStrc;

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* a0) { return (unsigned int)dbg_1403A9280::SEED_RollRandomNumber((dbg_1403A9280::Object_1403A9280*)a0); }

static __forceinline int sub_000000014065B080(void* pArg1, int nArg2, int nArg3)
{
    if (nArg3 <= nArg2)
    {
        return nArg2;
    }
    int nLocal1 = nArg3 - nArg2;
    if (nLocal1 & nLocal1 - 1)
    {
        return nArg2 + SEED_RollRandomNumber((D2SeedStrc*)pArg1) % (unsigned int)nLocal1;
    }
    else
    {
        return nArg2 + (SEED_RollRandomNumber((D2SeedStrc*)pArg1) & nLocal1 - 1);
    }
}

}
namespace dbg_140D9F9E0 {
extern int g_0000000149EAA358;
struct Game_14031BB80;
void sub_000000014031BB80(Game_14031BB80*, char const*);   // 0x000000014031BB80
static __forceinline void Call_sub_000000014031BB80(void* a0, void* a1, void* a2, int a3) { sub_000000014031BB80((Game_14031BB80*)a0, (char const*)a1); }
extern "C" unsigned long long strlen(const char*);

static __forceinline void QUESTS_DebugOutput(void* pArg1, void* pArg2, void* pArg3, int nArg4)
{
    Call_sub_000000014031BB80(pArg1, pArg2, (void*)strlen((const char*)pArg2), 4);
}

}
#define BC_ASSERT(...) ((void)0)
struct D2GameStrc;
struct D2QuestStateStrc
{
    unsigned short awOrder[5];              // 0x000
    char _unk0x00A[0x2];
    short nStones;                          // 0x00C
};
struct D2QuestDataStrc
{
    char _unk0x000[0x8];
    D2GameStrc* pGame;                      // 0x008
    char _unk0x010[0x1];
    unsigned char bNotIntro;                // 0x011
    char _unk0x012[0x1];
    unsigned char nState;                   // 0x013
    unsigned char nLastState;               // 0x014
    char _unk0x015[0x7];
    unsigned char nStatusFlags;             // 0x01C
    char _unk0x01D[0x3];
    char tState[1];                         // 0x020
};

static __forceinline void* QUESTS_GetGlobalSeed(void* a0) { return (void*)dbg_140DA1040::QUESTS_GetGlobalSeed((dbg_140DA1040::Object_140DA1040*)a0); }
static __forceinline int sub_000000014065B080(void* a0, int a1, int a2) { return dbg_14065B080::sub_000000014065B080((void*)a0, a1, a2); }
int sub_00000001400D0630(char*, char const*, ...);   // 0x00000001400D0630
static __forceinline void QUESTS_DebugOutput(void* a0, void* a1, void* a2, int a3) { dbg_140D9F9E0::QUESTS_DebugOutput((void*)a0, (void*)a1, (void*)a2, a3); }

// 0x00000001403CD540
void ACT1Q4_SetMonolithOrder(D2QuestDataStrc* pQuestInfo)
{
    D2QuestStateStrc* pState = (D2QuestStateStrc*)&pQuestInfo->tState;
    int aStones[] = { 17, 18, 19, 20, 21 };
    int nStones = 5;
    D2_ASSERT(pQuestInfo);
    int i;
    for (i = 0; i < nStones; ++i)
        pState->awOrder[i] = 0;
    pState->nStones = 0;
    i = 0;
    void* ptSeed = QUESTS_GetGlobalSeed(pQuestInfo->pGame);
    while (i < nStones)
    {
        int nStone = sub_000000014065B080(ptSeed, 0, nStones);
        if (!pState->awOrder[nStone])
        {
            char szMessage[80];
            sub_00000001400D0630(szMessage, "stone %d is class %d", nStone, aStones[i]);
            QUESTS_DebugOutput(pQuestInfo->pGame, szMessage, __FILE__, __LINE__);
            pState->awOrder[nStone] = aStones[i];
            ++i;
        }
    }
}
