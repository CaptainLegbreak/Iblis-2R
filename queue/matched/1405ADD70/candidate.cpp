// Removes element nIndex from an unordered array of 0x9B-byte records by moving the last record into its slot and
// dropping the end pointer by one record.

struct Data_1405B0740
{
    char aData[0x9B];
};

struct Array_1405ADD70
{
    char unk0x00[0x38];
    Data_1405B0740* pBegin;                 // 0x38
    Data_1405B0740* pEnd;                   // 0x40

    void RemoveSwap(unsigned long long nIndex);
};

// 0x00000001405ADD70
void Array_1405ADD70::RemoveSwap(unsigned long long nIndex)
{
    Data_1405B0740 tLast = pEnd[-1];
    pBegin[nIndex] = tLast;
    --pEnd;
}
