// A 0x160-byte element with its own copy constructor, assignment and destructor.
struct Element_14059E890
{
    unsigned char aData[0x160];

    Element_14059E890(const Element_14059E890& tOther);   // 0x00000001405A1BD0
    Element_14059E890& operator=(const Element_14059E890& tOther);   // 0x00000001405A1D40
    ~Element_14059E890();   // 0x00000001405A1CA0
};

struct Owner_14059E890
{
    char pad00[0x38];
    Element_14059E890* pBegin;              // 0x38
    Element_14059E890* pEnd;                // 0x40
};

// Removes element nIndex by copying the last element into its place and destroying the last.
// 0x000000014059E890
void sub_000000014059E890(Owner_14059E890* pOwner, unsigned long long nIndex)
{
    Element_14059E890 tLast(pOwner->pEnd[-1]);
    pOwner->pBegin[nIndex] = tLast;
    (pOwner->pEnd - 1)->~Element_14059E890();
    --pOwner->pEnd;
}
