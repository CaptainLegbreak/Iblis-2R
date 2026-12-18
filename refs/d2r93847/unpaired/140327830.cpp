// The int at +0x94 of the level's record (0x14032C200).

struct sub_000000014032C200_Record
{
    char _unk0x00[0x94];
    int nField94;                                    // +0x94
};

sub_000000014032C200_Record* sub_000000014032C200(unsigned char nDataSet, int nLevelId);   // 0x000000014032C200

// 0x0000000140327830
int DRLG_GetSaveMonstersFromLevelId(unsigned char nDataSet, int nLevelId)
{
    return sub_000000014032C200(nDataSet, nLevelId)->nField94;
}
