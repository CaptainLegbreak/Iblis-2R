struct Element_140539020
{
    unsigned char aData[0x88];
};

struct Owner_140539020
{
    char unk0x00[0x38];
    Element_140539020* pElements;           // 0x38
};

// Swaps two of the owner's 0x88-byte elements.
// 0x0000000140539020
void sub_0000000140539020(Owner_140539020* pOwner, unsigned long long nFirst, unsigned long long nSecond)
{
    Element_140539020& tSecond = pOwner->pElements[nSecond];
    Element_140539020& tFirst = pOwner->pElements[nFirst];
    Element_140539020 tTemp = tFirst;
    tFirst = tSecond;
    tSecond = tTemp;
}
