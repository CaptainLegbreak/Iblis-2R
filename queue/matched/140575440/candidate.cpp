// A 0x250-byte element with its own copy constructor, assignment and destructor.
struct Element_140575440
{
    unsigned char aData[0x250];

    Element_140575440(const Element_140575440& tOther);   // 0x000000014057D030
    Element_140575440& operator=(const Element_140575440& tOther);   // 0x000000014057D2D0
    ~Element_140575440();   // 0x000000014057D210
};

struct Owner_140575440
{
    char pad00[0x38];
    Element_140575440* pBegin;              // 0x38
    Element_140575440* pEnd;                // 0x40
};

// Removes element nIndex by copying the last element into its place and destroying the last.
// 0x0000000140575440
void sub_0000000140575440(Owner_140575440* pOwner, unsigned long long nIndex)
{
    Element_140575440 tLast(pOwner->pEnd[-1]);
    pOwner->pBegin[nIndex] = tLast;
    (pOwner->pEnd - 1)->~Element_140575440();
    --pOwner->pEnd;
}
