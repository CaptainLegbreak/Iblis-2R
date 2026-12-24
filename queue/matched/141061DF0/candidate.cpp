struct D2Record1410E60C0Strc
{
    unsigned char pad0x00[0x40];        // 0x00
    int nValue;                         // 0x40
};

// Returns twice the record's value at +0x40.
// 0x0000000141061DF0
int sub_0000000141061DF0(D2Record1410E60C0Strc* pRecord)
{
    return pRecord->nValue * 2;
}
