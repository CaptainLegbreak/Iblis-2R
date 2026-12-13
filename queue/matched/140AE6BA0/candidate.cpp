struct Table_140AE6BA0
{
    void* pVtbl;
    const unsigned int* pWide;      // 0x08
    const unsigned short* pNarrow;  // 0x10
};

// Reads the value a packed handle points at: the top four bits pick the kind, the rest is the index.
// 0x0000000140AE6BA0
unsigned int sub_0000000140AE6BA0(const Table_140AE6BA0* pTable, unsigned int nHandle)
{
    unsigned int nIndex = nHandle & 0x0FFFFFFF;
    switch (nHandle >> 28)
    {
    case 0:
    case 1:
    case 3:
    case 6:
    case 7:
    case 14:
        return 1;
    case 4:
    case 8:
        if (nIndex == 0)
            return 0;
        return pTable->pWide[nIndex];
    case 2:
        if (nIndex == 0)
            return 0;
        return *reinterpret_cast<const unsigned short*>(&pTable->pWide[nIndex]);
    case 5:
    case 9:
        return pTable->pNarrow[nIndex];
    default:
        return 0;
    }
}
