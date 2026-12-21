struct Text_140F58E60
{
    char pad00[0x10];
    int nCapacity;      // 0x10, negative when the text lives on the heap
    char pad14[0xC];
    union
    {
        char aInline[8];
        const char* pHeap;
    };                  // 0x20

    const char* Get() const { return nCapacity >= 0 ? aInline : pHeap; }
};

struct Owner_140F58E60
{
    char pad00[0x50];
    Text_140F58E60* pName;     // 0x50
    char pad58[0x108 - 0x58];
    char tLabel[1];     // 0x108
};

void sub_00000001407E6720(void* pLabel, const char* szText, void* pExtra);   // 0x00000001407E6720
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001407EC940(Owner_140F58E60* pOwner);   // 0x00000001407EC940
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Copies the name into the label, then refreshes the owner.
// 0x0000000140F58E60
bool sub_0000000140F58E60(Owner_140F58E60* pOwner)
{
    char* pLabel = pOwner->tLabel;
    sub_00000001407E6720(pLabel, pOwner->pName ? pOwner->pName->Get() : 0, 0);
    sub_00000001407EC940(pOwner);
    return true;
}
