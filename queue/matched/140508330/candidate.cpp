void Release(void* pItem);   // 0x00000001408DF3D0
// iblis: differs the item is passed in rcx

struct ItemRef_140508330
{
    void* pItem;

    ItemRef_140508330(ItemRef_140508330&& other)
    {
        pItem = other.pItem;
        other.pItem = 0;
    }

    ItemRef_140508330& operator=(ItemRef_140508330&& other)
    {
        if (pItem)
            Release(pItem);
        pItem = other.pItem;
        other.pItem = 0;
        return *this;
    }

    ~ItemRef_140508330()
    {
        if (pItem)
            Release(pItem);
    }
};

struct Element_140508330
{
    ItemRef_140508330 tItem;                // 0x00
    int nValue1;                            // 0x08
    int nValue2;                            // 0x0C
    int nValue3;                            // 0x10
};

struct Owner_140508330
{
    char unk0x00[0x38];
    Element_140508330* pBegin;                    // 0x38
    Element_140508330* pEnd;                      // 0x40
};

// Removes the element at nIndex by moving the last element into its place, then drops the last element.
// 0x0000000140508330
void sub_0000000140508330(Owner_140508330* pOwner, unsigned long long nIndex)
{
    Element_140508330 tLast(static_cast<Element_140508330&&>(pOwner->pEnd[-1]));
    pOwner->pBegin[nIndex] = static_cast<Element_140508330&&>(tLast);
    pOwner->pEnd[-1].~Element_140508330();
    --pOwner->pEnd;
}
