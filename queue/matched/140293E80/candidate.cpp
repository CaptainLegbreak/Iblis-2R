struct Record_1400C5F30 { char aData[0x1CC]; };
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId); // 0x00000001400C5F30
// 0x0000000140293E80
int sub_0000000140293E80(unsigned char nVersion, int, int, int nId, int nLevel)
{
    Record_1400C5F30* pRecord = sub_00000001400C5F30(nVersion, nId);
    if (!pRecord) return 0;
    {
        const int* pValues = (const int*)(pRecord->aData + 0x144);
        if (nLevel <= 0) return pValues[0];
        int nResult;
        if (nLevel > 16) nResult = (nLevel - 16) * pValues[3] + 8 * pValues[2] + 7 * pValues[1];
        else if (nLevel > 8) nResult = (nLevel - 8) * pValues[2] + 7 * pValues[1];
        else nResult = (nLevel - 1) * pValues[1];
        return pValues[0] + nResult;
    }
    return 0;
}

