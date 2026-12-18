struct TerrorZoneLevelGroupTxt
{
    char _unk0x00[0x10];
    unsigned short wNameStr;                         // +0x10
};

const TerrorZoneLevelGroupTxt* sub_000000014032C5A0_GetLevelGroupRecord(unsigned char nDataSet, int nLevelGroup);   // 0x000000014032C5A0
const wchar_t* sub_0000000143E2B730_Unknown(unsigned short nStringId);

// 0x00000001400C7A00
const wchar_t* sub_00000001400C7A00(unsigned char nDataSet, int nLevelGroup)
{
    const TerrorZoneLevelGroupTxt* pRecord = sub_000000014032C5A0_GetLevelGroupRecord(nDataSet, nLevelGroup);
    if (pRecord)
    {
        return sub_0000000143E2B730_Unknown(pRecord->wNameStr);
    }

    return sub_0000000143E2B730_Unknown(0x150D);
}
