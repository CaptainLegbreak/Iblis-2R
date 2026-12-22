struct Text_140F5B000
{
    char pad00[0x10];
    int nCapacity;      // 0x10, negative when the text lives on the heap
    char pad14[0xC];
    union
    {
        char aInline[8];
        const char* pHeap;
    };                  // 0x28

    const char* Get() const { return nCapacity >= 0 ? aInline : pHeap; }
};

struct Owner_140F5B000
{
    char pad00[0x14];
    unsigned short nFlags;      // 0x14
    char pad16[0x50 - 0x16];
    Text_140F5B000* pName;     // 0x50
    char pad58[0x114 - 0x58];
    char tLabel[1];     // 0x114
};

void sub_00000001407E6720(void* pLabel, const char* szText, void* pExtra);   // 0x00000001407E6720
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Clears flag 8 and copies the name into the label.
// 0x0000000140F5B000
bool sub_0000000140F5B000(Owner_140F5B000* pOwner)
{
    pOwner->nFlags &= ~8;
    char* pLabel = pOwner->tLabel;
    sub_00000001407E6720(pLabel, pOwner->pName ? pOwner->pName->Get() : 0, 0);
    return true;
}
