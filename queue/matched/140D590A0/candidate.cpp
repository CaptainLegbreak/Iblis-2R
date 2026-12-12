struct D2Record140D590A0Strc
{
    unsigned char pad0x00[0x20];        // 0x00
    unsigned char nField;               // 0x20
};

// Returns a field of its record argument, widened.
// 0x0000000140D590A0
int sub_0000000140D590A0(D2Record140D590A0Strc* pRecord)
{
    return pRecord->nField;
}
