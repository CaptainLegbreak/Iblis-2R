struct Element_1406F5AA0
{
    char aData[0x20];
};

void sub_00000001406F5FD0(Element_1406F5AA0* pElement);   // 0x00000001406F5FD0

struct Owner_1406F5AA0
{
    char pad00[0x38];
    Element_1406F5AA0* pBegin;              // 0x38
    Element_1406F5AA0* pEnd;                // 0x40
};

// Clears the element vector at +0x38: destroys every element, then sets the end back to the beginning.
// 0x00000001406F5AA0
void sub_00000001406F5AA0(Owner_1406F5AA0* pOwner)
{
    Element_1406F5AA0* pEnd = pOwner->pEnd;
    for (Element_1406F5AA0* pElement = pOwner->pBegin; pElement != pEnd; ++pElement)
        sub_00000001406F5FD0(pElement);
    pOwner->pEnd = pOwner->pBegin;
}
