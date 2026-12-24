struct D2Record140A1D3A0Strc
{
    unsigned char pad0x00[0x8];         // 0x00
    void* nField;                       // 0x08
};

// Returns the address of a member of its record argument.
// 0x00000001409AA790
void** sub_00000001409AA790(void* pUnused0, D2Record140A1D3A0Strc* pRecord)
{
    return &pRecord->nField;
}
