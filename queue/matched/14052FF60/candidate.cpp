// A 0x160-byte element with its own copy constructor, assignment and destructor.
struct Element_14052FF60
{
    unsigned char aData[0x160];

    Element_14052FF60(const Element_14052FF60& tOther);   // 0x00000001405332A0
    Element_14052FF60& operator=(const Element_14052FF60& tOther);   // 0x0000000140533410
    ~Element_14052FF60();   // 0x0000000140533370
};

struct Owner_14052FF60
{
    char pad00[0x38];
    Element_14052FF60* pBegin;              // 0x38
    Element_14052FF60* pEnd;                // 0x40
};

// Removes element nIndex by copying the last element into its place and destroying the last.
// 0x000000014052FF60
void sub_000000014052FF60(Owner_14052FF60* pOwner, unsigned long long nIndex)
{
    Element_14052FF60 tLast(pOwner->pEnd[-1]);
    pOwner->pBegin[nIndex] = tLast;
    (pOwner->pEnd - 1)->~Element_14052FF60();
    --pOwner->pEnd;
}
