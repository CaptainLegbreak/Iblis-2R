void sub_0000000140950CC0(void* pItem);   // 0x0000000140950CC0
// iblis: differs the item is passed in rcx

struct ItemRef_140576D40
{
    void* pItem;

    ItemRef_140576D40(ItemRef_140576D40&& other)
    {
        pItem = other.pItem;
        other.pItem = 0;
    }

    ItemRef_140576D40& operator=(ItemRef_140576D40&& other)
    {
        if (pItem)
            sub_0000000140950CC0(pItem);
        pItem = other.pItem;
        other.pItem = 0;
        return *this;
    }

    ~ItemRef_140576D40()
    {
        if (pItem)
            sub_0000000140950CC0(pItem);
    }
};

struct Element_140576D40
{
    ItemRef_140576D40 tItem;                // 0x00
    int nValue1;                            // 0x08
    int nValue2;                            // 0x0C
    int nValue3;                            // 0x10
};

struct Owner_140576D40
{
    char unk0x00[0x38];
    Element_140576D40* pBegin;                    // 0x38
    Element_140576D40* pEnd;                      // 0x40
};

// Removes the element at nIndex by moving the last element into its place, then drops the last element.
// 0x0000000140576D40
void sub_0000000140576D40(Owner_140576D40* pOwner, unsigned long long nIndex)
{
    Element_140576D40 tLast(static_cast<Element_140576D40&&>(pOwner->pEnd[-1]));
    pOwner->pBegin[nIndex] = static_cast<Element_140576D40&&>(tLast);
    pOwner->pEnd[-1].~Element_140576D40();
    --pOwner->pEnd;
}
