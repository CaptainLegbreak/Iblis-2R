struct D2Record14092F770Strc
{
    unsigned char pad0x00[0x5C];        // 0x00
    int nField;                         // 0x5C
};

// True when a member of the record argument == 6.
// 0x000000014092F770
bool sub_000000014092F770(void* pUnused0, D2Record14092F770Strc* pRecord)
{
    return pRecord->nField == 6;
}
