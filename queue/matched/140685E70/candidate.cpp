struct Element_140685E70
{
    char aData[0x20];
};

void sub_00000001406863A0(Element_140685E70* pElement);   // 0x00000001406863A0

struct Owner_140685E70
{
    char pad00[0x38];
    Element_140685E70* pBegin;              // 0x38
    Element_140685E70* pEnd;                // 0x40
};

// Clears the element vector at +0x38: destroys every element, then sets the end back to the beginning.
// 0x0000000140685E70
void sub_0000000140685E70(Owner_140685E70* pOwner)
{
    Element_140685E70* pEnd = pOwner->pEnd;
    for (Element_140685E70* pElement = pOwner->pBegin; pElement != pEnd; ++pElement)
        sub_00000001406863A0(pElement);
    pOwner->pEnd = pOwner->pBegin;
}
