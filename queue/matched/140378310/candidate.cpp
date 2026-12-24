struct D2Record1403C3FE0Strc
{
    unsigned char pad0x00[0x18];        // 0x00
    void* nField;                       // 0x18
};

// Returns the address of a member of its record argument.
// 0x0000000140378310
void** sub_0000000140378310(D2Record1403C3FE0Strc* pRecord)
{
    return &pRecord->nField;
}
