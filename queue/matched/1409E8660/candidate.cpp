struct sub_00000001409E8660_Table
{
    char aUnk00[6];
    unsigned char aEntries[0x100];          // 0x06
};

struct sub_00000001409E8660_Owner
{
    char aUnk00[0x18];
    sub_00000001409E8660_Table* pTable;     // 0x18
};

// 0x00000001409E8660
unsigned int sub_00000001409E8660(sub_00000001409E8660_Owner* pThis, unsigned int* pIndex)
{
    sub_00000001409E8660_Table* pTable = pThis->pTable;
    unsigned int nFound = 0;
    unsigned int nValue = 0;
    for (unsigned int nIndex = *pIndex + 1; nIndex < 0x100; ++nIndex)
    {
        nValue = pTable->aEntries[nIndex];
        if (nValue != 0)
        {
            nFound = nIndex;
            break;
        }
    }
    *pIndex = nFound;
    return nValue;
}
