struct D2Record140A1D890Strc
{
    unsigned char pad0x00[0x34];        // 0x00
    int nField;                         // 0x34
};

// Returns the address of a member of its record argument.
// 0x00000001409AAC80
int* sub_00000001409AAC80(D2Record140A1D890Strc* pRecord)
{
    return &pRecord->nField;
}
