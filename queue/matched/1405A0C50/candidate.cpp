struct Element_1405A0C50
{
    char a[0x418];
};

struct Owner_1405A0C50
{
    char pad00[0x38];
    Element_1405A0C50* pBegin;              // 0x38
    Element_1405A0C50* pEnd;                // 0x40
};

void sub_00000001405A3480(Element_1405A0C50* pElement);   // 0x00000001405A3480

// Clears a vector of 0x418-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x00000001405A0C50
void sub_00000001405A0C50(Owner_1405A0C50* pOwner)
{
    Element_1405A0C50* pEnd = pOwner->pEnd;
    for (Element_1405A0C50* p = pOwner->pBegin; p != pEnd; ++p)
        sub_00000001405A3480(p);
    pOwner->pEnd = pOwner->pBegin;
}
