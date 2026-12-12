struct D2Record141501020Strc
{
    unsigned char pad0x00[0x14];        // 0x00
    unsigned char nField;               // 0x14
};

// Returns a field of its record argument, widened.
// 0x0000000141501020
int sub_0000000141501020(D2Record141501020Strc* pRecord)
{
    return pRecord->nField;
}
