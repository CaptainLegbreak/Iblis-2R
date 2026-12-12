struct D2Record140A1D890Strc
{
    unsigned char pad0x00[0x34];        // 0x00
    int nField;                         // 0x34
};

// Returns the address of a member of its record argument.
// 0x0000000140A1D890
int* sub_0000000140A1D890(D2Record140A1D890Strc* pRecord)
{
    return &pRecord->nField;
}
