struct Element_14061D3B0
{
    char a[0x6B0];
};

struct Owner_14061D3B0
{
    char pad00[0x38];
    Element_14061D3B0* pBegin;              // 0x38
    Element_14061D3B0* pEnd;                // 0x40
};

void sub_00000001406201D0(Element_14061D3B0* pElement);   // 0x00000001406201D0

// Clears a vector of 0x6B0-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x000000014061D3B0
void sub_000000014061D3B0(Owner_14061D3B0* pOwner)
{
    Element_14061D3B0* pEnd = pOwner->pEnd;
    for (Element_14061D3B0* p = pOwner->pBegin; p != pEnd; ++p)
        sub_00000001406201D0(p);
    pOwner->pEnd = pOwner->pBegin;
}
