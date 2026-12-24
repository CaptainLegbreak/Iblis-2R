struct D2Record1408F6270Strc
{
    unsigned char pad0x00[0x98];        // 0x00
    void* nField;                       // 0x98
};

// Returns a field of its record argument.
// 0x0000000140884E30
void* sub_0000000140884E30(void* pUnused0, D2Record1408F6270Strc* pRecord)
{
    return pRecord->nField;
}
