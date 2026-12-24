struct D2Record141450770Strc
{
    unsigned char pad0x00[0x19];        // 0x00
    unsigned char nField;               // 0x19
};

// Returns a field of its record argument, widened.
// 0x00000001413C2130
int sub_00000001413C2130(D2Record141450770Strc* pRecord)
{
    return pRecord->nField;
}
