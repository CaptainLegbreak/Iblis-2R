struct D2Record140620000Strc
{
    unsigned char pad0x00[0x60];        // 0x00
    void* nField;                       // 0x60
};

// Returns the address of a member of its record argument.
// 0x00000001405B06B0
void** sub_00000001405B06B0(D2Record140620000Strc* pRecord)
{
    return &pRecord->nField;
}
