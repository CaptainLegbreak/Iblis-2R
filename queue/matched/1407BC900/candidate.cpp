struct D2Record1407BC900Strc
{
    unsigned char pad0x00[0x10];        // 0x00
    void* nField;                       // 0x10
};

// Returns the address of a member of its record argument.
// 0x00000001407BC900
void** sub_00000001407BC900(D2Record1407BC900Strc* pRecord)
{
    return &pRecord->nField;
}
