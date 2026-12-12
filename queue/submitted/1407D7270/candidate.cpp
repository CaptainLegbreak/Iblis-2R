struct D2Record1407D7270Strc
{
    void* pUnknown;                     // 0x00
    void* pEntries[1];                  // 0x08
};

// Stores a pointer in the record's array at the given index.
// 0x00000001407D7270
void sub_00000001407D7270(D2Record1407D7270Strc* pRecord, __int64 nIndex, void* pValue)
{
    pRecord->pEntries[nIndex] = pValue;
}
