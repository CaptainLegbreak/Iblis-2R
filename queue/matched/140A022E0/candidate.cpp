struct D2Record140A022E0Strc
{
    unsigned char pad0x00[0x90];        // 0x00
    void* nField;                       // 0x90
};

// Returns the address of a member of its record argument.
// 0x0000000140A022E0
void** sub_0000000140A022E0(D2Record140A022E0Strc* pRecord)
{
    return &pRecord->nField;
}
