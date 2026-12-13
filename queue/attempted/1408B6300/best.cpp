struct Element_1408B6300
{
    char a[0x6B0];
};

struct Owner_1408B6300
{
    char pad00[0x38];
    Element_1408B6300* pBegin;              // 0x38
    Element_1408B6300* pEnd;                // 0x40
};

void sub_00000001408B7170(Element_1408B6300* pElement);   // 0x00000001408B7170

// Clears a vector of 0x6B0-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x00000001408B6300
void sub_00000001408B6300(Owner_1408B6300* pOwner)
{
    Element_1408B6300* pEnd = pOwner->pEnd;
    for (Element_1408B6300* p = pOwner->pBegin; p != pEnd; ++p)
        sub_00000001408B7170(p);
    pOwner->pEnd = pOwner->pBegin;
}
