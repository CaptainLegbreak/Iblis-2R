struct D2Record1408F6270Strc
{
    unsigned char pad0x00[0x98];        // 0x00
    void* nField;                       // 0x98
};

// Returns a field of its record argument.
// 0x00000001408F6270
void* sub_00000001408F6270(void* pUnused0, D2Record1408F6270Strc* pRecord)
{
    return pRecord->nField;
}
