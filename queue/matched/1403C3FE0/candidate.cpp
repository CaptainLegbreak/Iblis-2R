struct D2Record1403C3FE0Strc
{
    unsigned char pad0x00[0x18];        // 0x00
    void* nField;                       // 0x18
};

// Returns the address of a member of its record argument.
// 0x00000001403C3FE0
void** sub_00000001403C3FE0(D2Record1403C3FE0Strc* pRecord)
{
    return &pRecord->nField;
}
