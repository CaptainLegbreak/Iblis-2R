struct Element_14061D7B0
{
    unsigned char aData[0x9b];
};

struct Owner_14061D7B0
{
    char unk0x00[0x38];
    Element_14061D7B0* pElements;           // 0x38
};

// Swaps two of the owner's 0x9b-byte elements.
// 0x000000014061D7B0
void sub_000000014061D7B0(Owner_14061D7B0* pOwner, unsigned long long nFirst, unsigned long long nSecond)
{
    Element_14061D7B0& tSecond = pOwner->pElements[nSecond];
    Element_14061D7B0& tFirst = pOwner->pElements[nFirst];
    Element_14061D7B0 tTemp = tFirst;
    tFirst = tSecond;
    tSecond = tTemp;
}
