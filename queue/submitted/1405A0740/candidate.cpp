struct Element_1405A0740
{
    char a[0x6B0];
};

struct Owner_1405A0740
{
    char pad00[0x38];
    Element_1405A0740* pBegin;              // 0x38
    Element_1405A0740* pEnd;                // 0x40
};

void sub_00000001405A2960(Element_1405A0740* pElement);   // 0x00000001405A2960

// Clears a vector of 0x6B0-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x00000001405A0740
void sub_00000001405A0740(Owner_1405A0740* pOwner)
{
    Element_1405A0740* pEnd = pOwner->pEnd;
    for (Element_1405A0740* p = pOwner->pBegin; p != pEnd; ++p)
        sub_00000001405A2960(p);
    pOwner->pEnd = pOwner->pBegin;
}
