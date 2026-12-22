void sub_000000014091C340(void* pItem);   // 0x000000014091C340
// iblis: differs the item is passed in rcx

struct Element_14059BC00
{
    char unk0x00[0x18];
    void* pItem;                            // 0x18
};

struct Owner_14059BC00
{
    char unk0x00[0x38];
    Element_14059BC00* pBegin;                    // 0x38
    Element_14059BC00* pEnd;                      // 0x40
};

// Releases the item of every element, then empties the vector at 0x38.
// 0x000000014059BC00
void sub_000000014059BC00(Owner_14059BC00* pOwner)
{
    Element_14059BC00* pEnd = pOwner->pEnd;
    for (Element_14059BC00* pElement = pOwner->pBegin; pElement != pEnd; ++pElement)
    {
        if (pElement->pItem)
            sub_000000014091C340(pElement->pItem);
    }
    pOwner->pEnd = pOwner->pBegin;
}
