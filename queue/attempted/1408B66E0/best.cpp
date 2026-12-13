struct Element_1408B66E0
{
    char a[0x6B0];
};

struct Owner_1408B66E0
{
    char pad00[0x38];
    Element_1408B66E0* pBegin;              // 0x38
    Element_1408B66E0* pEnd;                // 0x40
};

void sub_00000001408B7390(Element_1408B66E0* pElement);   // 0x00000001408B7390

// Clears a vector of 0x6B0-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x00000001408B66E0
void sub_00000001408B66E0(Owner_1408B66E0* pOwner)
{
    Element_1408B66E0* pEnd = pOwner->pEnd;
    for (Element_1408B66E0* p = pOwner->pBegin; p != pEnd; ++p)
        sub_00000001408B7390(p);
    pOwner->pEnd = pOwner->pBegin;
}
