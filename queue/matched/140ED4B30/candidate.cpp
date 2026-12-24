struct Text_140ED4B30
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

struct Owner_140ED4B30
{
    char pad00[0x50];
    Text_140ED4B30* pName;     // 0x50
    char pad58[0x108 - 0x58];
    char tLabel[1];     // 0x108
};

void sub_0000000140775600(void* pLabel, const char* szText, void* pExtra);   // 0x0000000140775600
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014077B820(Owner_140ED4B30* pOwner);   // 0x000000014077B820
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// Copies the name into the label, then refreshes the owner.
// 0x0000000140ED4B30
bool sub_0000000140ED4B30(Owner_140ED4B30* pOwner)
{
    char* pLabel = pOwner->tLabel;
    sub_0000000140775600(pLabel, pOwner->pName ? pOwner->pName->Get() : 0, 0);
    sub_000000014077B820(pOwner);
    return true;
}
