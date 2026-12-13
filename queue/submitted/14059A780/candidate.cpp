void sub_000000014090D6F0(void* pItem);   // 0x000000014090D6F0
// iblis: differs the item is passed in rcx

struct Element_14059A780
{
    char unk0x00[0x18];
    void* pItem;                            // 0x18
};

struct Owner_14059A780
{
    char unk0x00[0x38];
    Element_14059A780* pBegin;                    // 0x38
    Element_14059A780* pEnd;                      // 0x40
};

// Releases the item of every element, then empties the vector at 0x38.
// 0x000000014059A780
void sub_000000014059A780(Owner_14059A780* pOwner)
{
    Element_14059A780* pEnd = pOwner->pEnd;
    for (Element_14059A780* pElement = pOwner->pBegin; pElement != pEnd; ++pElement)
    {
        if (pElement->pItem)
            sub_000000014090D6F0(pElement->pItem);
    }
    pOwner->pEnd = pOwner->pBegin;
}
