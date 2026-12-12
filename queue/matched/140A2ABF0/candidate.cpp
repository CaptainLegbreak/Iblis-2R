struct D2Record140A2ABF0Strc
{
    unsigned char pad0x00[0x48];        // 0x00
    void* nField;                       // 0x48
};

// Returns the address of a member of its record argument.
// 0x0000000140A2ABF0
void** sub_0000000140A2ABF0(void* pUnused0, D2Record140A2ABF0Strc* pRecord)
{
    return &pRecord->nField;
}
