struct D2Record14092F780Strc
{
    unsigned char pad0x00[0x5C];        // 0x00
    int nField;                         // 0x5C
};

// True when a member of the record argument == 7.
// 0x000000014092F780
bool sub_000000014092F780(void* pUnused0, D2Record14092F780Strc* pRecord)
{
    return pRecord->nField == 7;
}
