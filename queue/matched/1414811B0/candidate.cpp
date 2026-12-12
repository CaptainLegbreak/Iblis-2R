struct D2Record1414811B0Strc
{
    unsigned char pad0x00[0x58];        // 0x00
    void* nField;                       // 0x58
};

// Returns the address of a member of its record argument.
// 0x00000001414811B0
void** sub_00000001414811B0(D2Record1414811B0Strc* pRecord)
{
    return &pRecord->nField;
}
