void sub_0000000140950CC0(void* pItem);   // 0x0000000140950CC0
// iblis: differs the item is passed in rcx

struct Element_140576CD0
{
    void* pItem;                            // 0x00
    char unk0x08[0x18 - 0x08];
};

struct Owner_140576CD0
{
    char unk0x00[0x38];
    Element_140576CD0* pBegin;                    // 0x38
    Element_140576CD0* pEnd;                      // 0x40
};

// Releases the item of every element, then empties the vector at 0x38.
// 0x0000000140576CD0
void sub_0000000140576CD0(Owner_140576CD0* pOwner)
{
    Element_140576CD0* pEnd = pOwner->pEnd;
    for (Element_140576CD0* pElement = pOwner->pBegin; pElement != pEnd; ++pElement)
    {
        if (pElement->pItem)
            sub_0000000140950CC0(pElement->pItem);
    }
    pOwner->pEnd = pOwner->pBegin;
}
