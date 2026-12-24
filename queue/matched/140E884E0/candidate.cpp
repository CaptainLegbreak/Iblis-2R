struct D2Record140F0C810Strc
{
    unsigned char pad0x00[0x28];        // 0x00
    void* nField;                       // 0x28
};

// Returns the address of a member of its record argument.
// 0x0000000140E884E0
void** sub_0000000140E884E0(D2Record140F0C810Strc* pRecord)
{
    return &pRecord->nField;
}
