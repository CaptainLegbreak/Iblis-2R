struct Element_1404CA780
{
    unsigned char aData[0x88];
};

struct Owner_1404CA780
{
    char unk0x00[0x38];
    Element_1404CA780* pElements;           // 0x38
};

// Swaps two of the owner's 0x88-byte elements.
// 0x00000001404CA780
void sub_00000001404CA780(Owner_1404CA780* pOwner, unsigned long long nFirst, unsigned long long nSecond)
{
    Element_1404CA780& tSecond = pOwner->pElements[nSecond];
    Element_1404CA780& tFirst = pOwner->pElements[nFirst];
    Element_1404CA780 tTemp = tFirst;
    tFirst = tSecond;
    tSecond = tTemp;
}
