struct D2Record14092F770Strc
{
    unsigned char pad0x00[0x5C];        // 0x00
    int nField;                         // 0x5C
};

// True when a member of the record argument == 6.
// 0x00000001408BDF00
bool sub_00000001408BDF00(void* pUnused0, D2Record14092F770Strc* pRecord)
{
    return pRecord->nField == 6;
}
