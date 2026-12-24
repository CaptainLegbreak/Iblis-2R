struct D2Record140A431C0Strc
{
    unsigned char pad0x00[0x5C];        // 0x00
    int nField;                         // 0x5C
};

// Returns the address of a member of its record argument.
// 0x00000001409D04D0
int* sub_00000001409D04D0(void* pUnused0, D2Record140A431C0Strc* pRecord)
{
    return &pRecord->nField;
}
