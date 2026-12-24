struct D2Record14136E580Strc
{
    unsigned char pad0x00[0x11];        // 0x00
    unsigned char nField;               // 0x11
};

// Returns a field of its record argument, widened.
// 0x00000001412DF830
int sub_00000001412DF830(D2Record14136E580Strc* pRecord)
{
    return pRecord->nField;
}
