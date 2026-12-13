struct Object_1403333B0
{
    char aPad00[0xE];
    unsigned short nLow : 8;        // 0x0E
    unsigned short nSlot : 5;
    unsigned short nHigh : 3;
    char aPad10[0x6D0];
    unsigned char nMode;            // 0x6E0
};

// Raises the 5-bit slot field to the computed value when that is not lower.
// 0x00000001403333B0
void sub_00000001403333B0(Object_1403333B0* pObject, int nBase, int nRow)
{
    int nPerRow = (pObject->nMode != 1) + 4;
    int nValue = nPerRow * nRow + nBase;
    if (nValue >= (int)pObject->nSlot)
        pObject->nSlot = nValue;
}
