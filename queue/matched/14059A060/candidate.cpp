struct Element_14059A060
{
    char a[0x1A0];
};

struct Owner_14059A060
{
    char pad00[0x38];
    Element_14059A060* pBegin;              // 0x38
    Element_14059A060* pEnd;                // 0x40
};

void sub_00000001405A2C50(Element_14059A060* pElement);   // 0x00000001405A2C50

// Clears a vector of 0x1A0-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x000000014059A060
void sub_000000014059A060(Owner_14059A060* pOwner)
{
    Element_14059A060* pEnd = pOwner->pEnd;
    for (Element_14059A060* p = pOwner->pBegin; p != pEnd; ++p)
        sub_00000001405A2C50(p);
    pOwner->pEnd = pOwner->pBegin;
}
