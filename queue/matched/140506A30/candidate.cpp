// A 0x250-byte element with its own copy constructor, assignment and destructor.
struct Element_140506A30
{
    unsigned char aData[0x250];

    Element_140506A30(const Element_140506A30& tOther);   // 0x000000014050E620
    Element_140506A30& operator=(const Element_140506A30& tOther);   // 0x000000014050E8C0
    ~Element_140506A30();   // 0x000000014050E800
};

struct Owner_140506A30
{
    char pad00[0x38];
    Element_140506A30* pBegin;              // 0x38
    Element_140506A30* pEnd;                // 0x40
};

// Removes element nIndex by copying the last element into its place and destroying the last.
// 0x0000000140506A30
void sub_0000000140506A30(Owner_140506A30* pOwner, unsigned long long nIndex)
{
    Element_140506A30 tLast(pOwner->pEnd[-1]);
    pOwner->pBegin[nIndex] = tLast;
    (pOwner->pEnd - 1)->~Element_140506A30();
    --pOwner->pEnd;
}
