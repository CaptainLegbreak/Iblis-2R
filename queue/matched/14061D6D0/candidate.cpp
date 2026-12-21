// Removes element nIndex from an unordered array of 0x9B-byte records by moving the last record into its slot and
// dropping the end pointer by one record.

struct Data_140620090
{
    char aData[0x9B];
};

struct Array_14061D6D0
{
    char unk0x00[0x38];
    Data_140620090* pBegin;                 // 0x38
    Data_140620090* pEnd;                   // 0x40

    void RemoveSwap(unsigned long long nIndex);
};

// 0x000000014061D6D0
void Array_14061D6D0::RemoveSwap(unsigned long long nIndex)
{
    Data_140620090 tLast = pEnd[-1];
    pBegin[nIndex] = tLast;
    --pEnd;
}
