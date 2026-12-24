struct Element_1405ADE50
{
    unsigned char aData[0x9b];
};

struct Owner_1405ADE50
{
    char unk0x00[0x38];
    Element_1405ADE50* pElements;           // 0x38
};

// Swaps two of the owner's 0x9b-byte elements.
// 0x00000001405ADE50
void sub_00000001405ADE50(Owner_1405ADE50* pOwner, unsigned long long nFirst, unsigned long long nSecond)
{
    Element_1405ADE50& tSecond = pOwner->pElements[nSecond];
    Element_1405ADE50& tFirst = pOwner->pElements[nFirst];
    Element_1405ADE50 tTemp = tFirst;
    tFirst = tSecond;
    tSecond = tTemp;
}
