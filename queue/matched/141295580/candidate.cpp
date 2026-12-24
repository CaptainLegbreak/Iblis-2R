struct D2Record14131BB30Strc
{
    unsigned char pad0x00[0x68];        // 0x00
    void* nField;                       // 0x68
};

// Returns the address of a member of its record argument.
// 0x0000000141295580
void** sub_0000000141295580(D2Record14131BB30Strc* pRecord)
{
    return &pRecord->nField;
}
