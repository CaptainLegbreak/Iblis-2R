struct D2Record140A1D3B0Strc
{
    unsigned char pad0x00[0x4];         // 0x00
    int nField;                         // 0x04
};

// Returns the address of a member of its record argument.
// 0x0000000140A1D3B0
int* sub_0000000140A1D3B0(void* pUnused0, D2Record140A1D3B0Strc* pRecord)
{
    return &pRecord->nField;
}
