struct Element_1408B6930
{
    char a[0x6B0];
};

struct Owner_1408B6930
{
    char pad00[0x38];
    Element_1408B6930* pBegin;              // 0x38
    Element_1408B6930* pEnd;                // 0x40
};

void sub_00000001405A1CA0(Element_1408B6930* pElement);   // 0x00000001405A1CA0

// Clears a vector of 0x6B0-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x00000001408B6930
void sub_00000001408B6930(Owner_1408B6930* pOwner)
{
    Element_1408B6930* pEnd = pOwner->pEnd;
    for (Element_1408B6930* p = pOwner->pBegin; p != pEnd; ++p)
        sub_00000001405A1CA0(p);
    pOwner->pEnd = pOwner->pBegin;
}
