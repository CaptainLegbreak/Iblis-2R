void Release(void* pItem);   // 0x00000001408DF3D0
// iblis: differs the item is passed in rcx

struct Element_1405082C0
{
    void* pItem;                            // 0x00
    char unk0x08[0x18 - 0x08];
};

struct Owner_1405082C0
{
    char unk0x00[0x38];
    Element_1405082C0* pBegin;                    // 0x38
    Element_1405082C0* pEnd;                      // 0x40
};

// Releases the item of every element, then empties the vector at 0x38.
// 0x00000001405082C0
void sub_00000001405082C0(Owner_1405082C0* pOwner)
{
    Element_1405082C0* pEnd = pOwner->pEnd;
    for (Element_1405082C0* pElement = pOwner->pBegin; pElement != pEnd; ++pElement)
    {
        if (pElement->pItem)
            Release(pElement->pItem);
    }
    pOwner->pEnd = pOwner->pBegin;
}
