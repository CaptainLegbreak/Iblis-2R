void Release(void* pItem);   // 0x00000001408AAD30
// iblis: differs the item is passed in rcx

struct Element_14052D2D0
{
    char unk0x00[0x18];
    void* pItem;                            // 0x18
};

struct Owner_14052D2D0
{
    char unk0x00[0x38];
    Element_14052D2D0* pBegin;                    // 0x38
    Element_14052D2D0* pEnd;                      // 0x40
};

// Releases the item of every element, then empties the vector at 0x38.
// 0x000000014052D2D0
void sub_000000014052D2D0(Owner_14052D2D0* pOwner)
{
    Element_14052D2D0* pEnd = pOwner->pEnd;
    for (Element_14052D2D0* pElement = pOwner->pBegin; pElement != pEnd; ++pElement)
    {
        if (pElement->pItem)
            Release(pElement->pItem);
    }
    pOwner->pEnd = pOwner->pBegin;
}
