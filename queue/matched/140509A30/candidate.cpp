// A 0x290-byte element with its own copy constructor, assignment and destructor.
struct Element_140509A30
{
    unsigned char aData[0x290];

    Element_140509A30(const Element_140509A30& tOther);   // 0x000000014050F1D0
    Element_140509A30& operator=(const Element_140509A30& tOther);   // 0x000000014050F400
    ~Element_140509A30();   // 0x000000014050F2E0
};

struct Owner_140509A30
{
    char pad00[0x38];
    Element_140509A30* pBegin;              // 0x38
    Element_140509A30* pEnd;                // 0x40
};

// Removes element nIndex by copying the last element into its place and destroying the last.
// 0x0000000140509A30
void sub_0000000140509A30(Owner_140509A30* pOwner, unsigned long long nIndex)
{
    Element_140509A30 tLast(pOwner->pEnd[-1]);
    pOwner->pBegin[nIndex] = tLast;
    (pOwner->pEnd - 1)->~Element_140509A30();
    --pOwner->pEnd;
}
