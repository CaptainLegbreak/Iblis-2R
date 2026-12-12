struct D2Record14136E580Strc
{
    unsigned char pad0x00[0x11];        // 0x00
    unsigned char nField;               // 0x11
};

// Returns a field of its record argument, widened.
// 0x000000014136E580
int sub_000000014136E580(D2Record14136E580Strc* pRecord)
{
    return pRecord->nField;
}
