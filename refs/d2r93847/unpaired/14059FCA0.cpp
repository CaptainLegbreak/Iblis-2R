// True unless quest 11's data exists with neither flag (+0x3C, +0x3D) set and its state (+0x64) other than 2.

struct D2GameStrc;

struct D2QuestDataStrc
{
    char _unk0x00[0x3C];
    unsigned char b3C;                               // +0x3C
    unsigned char b3D;                               // +0x3D
    char _unk0x3E[0x26];
    unsigned short n64;                              // +0x64
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x000000014059FCA0
int sub_000000014059FCA0(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 11);
    if (pQuestData && (pQuestData->b3C || pQuestData->b3D || pQuestData->n64 != 2))
    {
        return 0;
    }

    return 1;
}
