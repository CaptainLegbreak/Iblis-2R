struct Element_14070EA50
{
    char a[0x6B0];
};

struct Owner_14070EA50
{
    char pad00[0x38];
    Element_14070EA50* pBegin;              // 0x38
    Element_14070EA50* pEnd;                // 0x40
};

void sub_0000000140085F80(Element_14070EA50* pElement);   // 0x0000000140085F80

// Clears a vector of 0x6B0-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x000000014070EA50
void sub_000000014070EA50(Owner_14070EA50* pOwner)
{
    Element_14070EA50* pEnd = pOwner->pEnd;
    for (Element_14070EA50* p = pOwner->pBegin; p != pEnd; ++p)
        sub_0000000140085F80(p);
    pOwner->pEnd = pOwner->pBegin;
}
