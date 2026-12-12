struct D2Record1408F6250Strc
{
    unsigned char pad0x00[0x208];       // 0x00
    void* nField;                       // 0x208
};

// Returns a field of its record argument.
// 0x00000001408F6250
void* sub_00000001408F6250(void* pUnused0, D2Record1408F6250Strc* pRecord)
{
    return pRecord->nField;
}
