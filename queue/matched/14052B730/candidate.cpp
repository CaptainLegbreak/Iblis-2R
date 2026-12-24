struct Element_14052B730
{
    char a[0x1A0];
};

struct Owner_14052B730
{
    char pad00[0x38];
    Element_14052B730* pBegin;              // 0x38
    Element_14052B730* pEnd;                // 0x40
};

void sub_0000000140534320(Element_14052B730* pElement);   // 0x0000000140534320

// Clears a vector of 0x1A0-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x000000014052B730
void sub_000000014052B730(Owner_14052B730* pOwner)
{
    Element_14052B730* pEnd = pOwner->pEnd;
    for (Element_14052B730* p = pOwner->pBegin; p != pEnd; ++p)
        sub_0000000140534320(p);
    pOwner->pEnd = pOwner->pBegin;
}
