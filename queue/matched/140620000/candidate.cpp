struct D2Record140620000Strc
{
    unsigned char pad0x00[0x60];        // 0x00
    void* nField;                       // 0x60
};

// Returns the address of a member of its record argument.
// 0x0000000140620000
void** sub_0000000140620000(D2Record140620000Strc* pRecord)
{
    return &pRecord->nField;
}
