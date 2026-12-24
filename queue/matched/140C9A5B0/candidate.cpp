struct D2Record140D1D1C0Strc
{
    unsigned char pad0x00[0x48];        // 0x00
    unsigned char nField;               // 0x48
};

// Returns a field of its record argument, widened.
// 0x0000000140C9A5B0
int sub_0000000140C9A5B0(D2Record140D1D1C0Strc* pRecord)
{
    return pRecord->nField;
}
