struct D2Record1409E8590Strc
{
    unsigned char pad0x00[0x18];        // 0x00
    void* pValue;                       // 0x18
};

// Stores argument 2 in the record and returns 0.
// 0x00000001409E8590
int sub_00000001409E8590(D2Record1409E8590Strc* pRecord, void* pValue)
{
    pRecord->pValue = pValue;
    return 0;
}
