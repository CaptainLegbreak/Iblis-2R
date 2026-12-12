struct D2Record14136EF10Strc
{
    unsigned char pad0x00[0x20];        // 0x00
    unsigned short nField;              // 0x20
};

// Returns a field of its record argument, widened.
// 0x000000014136EF10
int sub_000000014136EF10(D2Record14136EF10Strc* pRecord)
{
    return pRecord->nField;
}
