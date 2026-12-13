// Expands indexed four-byte signed entries of the table into four-int vectors, one per output slot.
struct Entry_0000000140EB1600
{
    signed char aValue[4];
};

struct Int4_0000000140EB1600
{
    int aValue[4];
};

// 0x0000000140EB1600
void sub_0000000140EB1600(const Entry_0000000140EB1600* pTable, Int4_0000000140EB1600* pOut, Int4_0000000140EB1600* pEnd, const unsigned int* pIndex)
{
    for (; pOut < pEnd; ++pOut)
    {
        const Entry_0000000140EB1600& tEntry = pTable[*pIndex++];
        Int4_0000000140EB1600 tValue;
        tValue.aValue[0] = tEntry.aValue[0];
        tValue.aValue[1] = tEntry.aValue[1];
        tValue.aValue[2] = tEntry.aValue[2];
        tValue.aValue[3] = tEntry.aValue[3];
        *pOut = tValue;
    }
}
