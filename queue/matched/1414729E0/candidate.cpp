struct D2Record141501020Strc
{
    unsigned char pad0x00[0x14];        // 0x00
    unsigned char nField;               // 0x14
};

// Returns a field of its record argument, widened.
// 0x00000001414729E0
int sub_00000001414729E0(D2Record141501020Strc* pRecord)
{
    return pRecord->nField;
}
