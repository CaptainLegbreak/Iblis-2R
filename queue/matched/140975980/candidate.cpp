struct D2Record1409E8590Strc
{
    unsigned char pad0x00[0x18];        // 0x00
    void* pValue;                       // 0x18
};

// Stores argument 2 in the record and returns 0.
// 0x0000000140975980
int sub_0000000140975980(D2Record1409E8590Strc* pRecord, void* pValue)
{
    pRecord->pValue = pValue;
    return 0;
}
