struct D2Record14133A650Strc
{
    unsigned char pad0x00[0x78];        // 0x00
    void* nField;                       // 0x78
};

// Returns the address of a member of its record argument.
// 0x000000014133A650
void** sub_000000014133A650(void* pUnused0, D2Record14133A650Strc* pRecord)
{
    return &pRecord->nField;
}
