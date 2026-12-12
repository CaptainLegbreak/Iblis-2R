struct D2Record140A431C0Strc
{
    unsigned char pad0x00[0x5C];        // 0x00
    int nField;                         // 0x5C
};

// Returns the address of a member of its record argument.
// 0x0000000140A431C0
int* sub_0000000140A431C0(void* pUnused0, D2Record140A431C0Strc* pRecord)
{
    return &pRecord->nField;
}
