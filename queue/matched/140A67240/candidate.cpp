struct D2Record140AE0FD0Strc
{
    unsigned char pad0x00[0x70];        // 0x00
    int nField;                         // 0x70
};

// Returns a field of its record argument, widened.
// 0x0000000140A67240
__int64 sub_0000000140A67240(D2Record140AE0FD0Strc* pRecord)
{
    return pRecord->nField;
}
