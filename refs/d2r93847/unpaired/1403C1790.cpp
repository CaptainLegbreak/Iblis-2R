// The zero-based act of the hireling with this name id, or 0 when there is none.

struct D2HirelingTxt
{
    unsigned short wVersion;                         // +0x00
    char _unk0x02[0x2];
    int nId;                                         // +0x04
    int dwClass;                                     // +0x08
    unsigned int dwAct;                              // +0x0C
};

const D2HirelingTxt* DATATBLS_GetHirelingTxtByNameId(unsigned char nDataSet, int bExpansion, unsigned short wNameId);   // 0x0000000140396790

// 0x00000001403C1790
int sub_00000001403C1790(unsigned char nDataSet, int bExpansion, unsigned short wNameId)
{
    const D2HirelingTxt* pHirelingTxtRecord = DATATBLS_GetHirelingTxtByNameId(nDataSet, bExpansion, wNameId);
    if (pHirelingTxtRecord)
    {
        return pHirelingTxtRecord->dwAct - 1;
    }

    return 0;
}
