struct sub_00000001409DC6B0_Table
{
    char pad0x00[0x20];
    unsigned int nMaxIndex;                 // 0x20
    char pad0x24[0x4D8 - 0x24];
    const unsigned short* pValues;          // 0x4D8
    char pad0x4E0[0x664 - 0x4E0];
    int nState;                             // 0x664
};

struct sub_00000001409DC6B0_Owner
{
    char pad0x00[0x3A8];
    sub_00000001409DC6B0_Table* pTable;     // 0x3A8
};

// 0x00000001409DC6B0
int sub_00000001409DC6B0(const sub_00000001409DC6B0_Owner* pThis, unsigned int nIndex, unsigned int* pValue)
{
    int nResult = 0;
    const sub_00000001409DC6B0_Table* pTable = pThis->pTable;
    if (pTable != nullptr)
    {
        if (pTable->nState == 0xFFFF)
        {
            nResult = 6;
        }
        else if (nIndex > pTable->nMaxIndex)
        {
            nResult = 6;
        }
        else if (pValue != nullptr)
        {
            *pValue = pTable->pValues[nIndex];
        }
    }
    return nResult;
}
