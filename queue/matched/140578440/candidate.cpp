// A 0x290-byte element with its own copy constructor, assignment and destructor.
struct Element_140578440
{
    unsigned char aData[0x290];

    Element_140578440(const Element_140578440& tOther);   // 0x000000014057DBE0
    Element_140578440& operator=(const Element_140578440& tOther);   // 0x000000014057DE10
    ~Element_140578440();   // 0x000000014057DCF0
};

struct Owner_140578440
{
    char pad00[0x38];
    Element_140578440* pBegin;              // 0x38
    Element_140578440* pEnd;                // 0x40
};

// Removes element nIndex by copying the last element into its place and destroying the last.
// 0x0000000140578440
void sub_0000000140578440(Owner_140578440* pOwner, unsigned long long nIndex)
{
    Element_140578440 tLast(pOwner->pEnd[-1]);
    pOwner->pBegin[nIndex] = tLast;
    (pOwner->pEnd - 1)->~Element_140578440();
    --pOwner->pEnd;
}
