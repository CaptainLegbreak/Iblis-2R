struct Element_14059E830
{
    char a[0x160];
};

struct Owner_14059E830
{
    char pad00[0x38];
    Element_14059E830* pBegin;              // 0x38
    Element_14059E830* pEnd;                // 0x40
};

void sub_00000001405A1CA0(Element_14059E830* pElement);   // 0x00000001405A1CA0

// Clears a vector of 0x160-byte elements: destroys each in place, then sets the end back to the beginning.
// 0x000000014059E830
void sub_000000014059E830(Owner_14059E830* pOwner)
{
    Element_14059E830* pEnd = pOwner->pEnd;
    for (Element_14059E830* p = pOwner->pBegin; p != pEnd; ++p)
        sub_00000001405A1CA0(p);
    pOwner->pEnd = pOwner->pBegin;
}
