struct D2Record140D1D1F0Strc
{
    unsigned char pad0x00[0x40];        // 0x00
    unsigned char nField;               // 0x40
};

// Returns a field of its record argument, widened.
// 0x0000000140C9A5E0
int sub_0000000140C9A5E0(D2Record140D1D1F0Strc* pRecord)
{
    return pRecord->nField;
}
