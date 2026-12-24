#include "D2Assert.h"

struct Bits_140281330;
struct QuestInfo_1402E6260
{
    char unk0x00[0x0C];
    int bPickedSet;                         // 0x0C
    Bits_140281330* pQuestFlags;            // 0x10
};
struct Game_1402E6260
{
    char unk0x00[0x101];
    unsigned char bExpansion;               // 0x101
    char unk0x102[0x106 - 0x102];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x108 - 0x107];
    int nLadder;                            // 0x108
    char unk0x10C[0x21D8 - 0x10C];
    QuestInfo_1402E6260* pQuestControl;     // 0x21D8
};
struct Record_1402E6260
{
    int unk0x00;
    short nFirstSeason;                     // 0x04
    short nLastSeason;                      // 0x06
    int nQuest;                             // 0x08
    int nQuestAlternate;                    // 0x0C
    char unk0x10[0x20 - 0x10];
    unsigned int nCondition;                // 0x20
    unsigned char unk0x24;
    unsigned char nFlags;                   // 0x25
};
struct D2UnitStrc;
int sub_0000000140281330(Bits_140281330* pBits, int nRow, int nColumn);   // 0x0000000140281330
int sub_000000014028DCA0(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc);   // 0x000000014028DCA0

__forceinline int GetGlobalState(Game_1402E6260* pGame, int nQuest, int nState)
{
    QuestInfo_1402E6260* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bPickedSet);
    return sub_0000000140281330(pQuestControl->pQuestFlags, nQuest, nState);
}

// 0x00000001402E6260
bool sub_00000001402E6260(Game_1402E6260* pGame, const Record_1402E6260* pRecord, D2UnitStrc* pUnit, bool bAlternate)
{
    if (pRecord->nFlags & 1)
    {
        const int nFirstSeason = pRecord->nFirstSeason;
        if (!pGame->bExpansion && nFirstSeason && pRecord->nLastSeason >= 0)
        {
            if (!pGame->nLadder || nFirstSeason > 0)
                return false;
        }
    }
    if (pRecord->nFlags & 2)
    {
        const int nQuest = bAlternate ? pRecord->nQuestAlternate : pRecord->nQuest;
        if ((unsigned int)nQuest <= 41 && !GetGlobalState(pGame, nQuest, 0) && !GetGlobalState(pGame, nQuest, 15)
            && !GetGlobalState(pGame, nQuest, 13))
            return false;
    }
    if ((pRecord->nFlags & 4) && !sub_000000014028DCA0(pGame->nItemsTxtVersion, pUnit, pRecord->nCondition))
        return false;
    return true;
}
