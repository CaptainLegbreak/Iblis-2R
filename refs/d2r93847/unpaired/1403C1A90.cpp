// The hireling.txt row's hire description string, or null when the row is missing or has the empty string id
// 0x1506. The string lookup is redirected by D2RLoader to D2RCore. Written from the disassembly.

struct D2HirelingTxt
{
    char _unk0x00[0xEA];
    unsigned short wHireDesc;                        // +0xEA
};

const D2HirelingTxt* sub_00000001403965D0(unsigned char nDataSet, int bExpansion, int nId, int nLevel);   // 0x00000001403965D0
const wchar_t* sub_0000000143E2B730_Unknown(unsigned short nStringId);

// 0x00000001403C1A90
const wchar_t* sub_00000001403C1A90(unsigned char nDataSet, int bExpansion, int nId, int nLevel)
{
    const D2HirelingTxt* pRecord = sub_00000001403965D0(nDataSet, bExpansion, nId, nLevel);
    if (pRecord && pRecord->wHireDesc != 0x1506)
        return sub_0000000143E2B730_Unknown(pRecord->wHireDesc);
    return nullptr;
}
