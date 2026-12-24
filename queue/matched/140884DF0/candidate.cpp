struct D2Record1408F6220Strc
{
    unsigned char pad0x00[0x150];       // 0x00
    void* nField;                       // 0x150
};

// Returns a field of its record argument.
// 0x0000000140884DF0
void* sub_0000000140884DF0(void* pUnused0, D2Record1408F6220Strc* pRecord)
{
    return pRecord->nField;
}
