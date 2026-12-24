struct D2Record14092F760Strc
{
    unsigned char pad0x00[0x58];        // 0x00
    int nField;                         // 0x58
};

// True when a member of the record argument == 5.
// 0x00000001408BDEF0
bool sub_00000001408BDEF0(void* pUnused0, D2Record14092F760Strc* pRecord)
{
    return pRecord->nField == 5;
}
