struct D2Record140A022F0Strc
{
    unsigned char pad0x00[0xA8];        // 0x00
    void* nField;                       // 0xA8
};

// Returns the address of a member of its record argument.
// 0x000000014098F6E0
void** sub_000000014098F6E0(D2Record140A022F0Strc* pRecord)
{
    return &pRecord->nField;
}
