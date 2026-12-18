// The int at +0x98 of the level's record (0x14032C200).

struct sub_000000014032C200_Record
{
    char _unk0x00[0x98];
    int nField98;                                    // +0x98
};

sub_000000014032C200_Record* sub_000000014032C200(unsigned char nDataSet, int nLevelId);   // 0x000000014032C200

// 0x0000000140327810
int sub_0000000140327810(unsigned char nDataSet, int nLevelId)
{
    return sub_000000014032C200(nDataSet, nLevelId)->nField98;
}
