struct D2Record140A022F0Strc
{
    unsigned char pad0x00[0xA8];        // 0x00
    void* nField;                       // 0xA8
};

// Returns the address of a member of its record argument.
// 0x0000000140A022F0
void** sub_0000000140A022F0(D2Record140A022F0Strc* pRecord)
{
    return &pRecord->nField;
}
