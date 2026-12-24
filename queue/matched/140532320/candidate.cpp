struct Element_140532320
{
    char a[0x418];
};

struct Owner_140532320
{
    char pad00[0x38];
    Element_140532320* pBegin;              // 0x38
    Element_140532320* pEnd;                // 0x40
};

void sub_0000000140534B50(Element_140532320* pElement);   // 0x0000000140534B50

// Clears a vector of 0x418-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x0000000140532320
void sub_0000000140532320(Owner_140532320* pOwner)
{
    Element_140532320* pEnd = pOwner->pEnd;
    for (Element_140532320* p = pOwner->pBegin; p != pEnd; ++p)
        sub_0000000140534B50(p);
    pOwner->pEnd = pOwner->pBegin;
}
