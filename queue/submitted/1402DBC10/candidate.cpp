struct Record_1400DD730 { char aData[0x1CC]; };
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId); // 0x00000001400DD730
// 0x00000001402DBC10
int sub_00000001402DBC10(unsigned char nVersion, int, int, int nId, int nLevel)
{
    Record_1400DD730* pRecord = sub_00000001400DD730(nVersion, nId);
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

