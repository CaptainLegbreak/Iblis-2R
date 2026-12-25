struct EnumType_0000000140122310
{
    unsigned char reserved[16];
    EnumType_0000000140122310* pBase;      // 0x10
};
struct Widget
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual EnumType_0000000140122310* type() = 0;
};
struct Panel_140C8A140 : Widget
{
    unsigned char pad008[0x168 - 0x08];
    Panel_140C8A140* p168;                           // 0x168
    Panel_140C8A140* p170;                           // 0x170
    Panel_140C8A140* pItemList;                      // 0x178
    unsigned char pad180[0x200 - 0x180];
    Panel_140C8A140* p200;                           // 0x200
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
EnumType_0000000140122310* sub_0000000140C39AE0();   // 0x0000000140C39AE0
Widget* sub_0000000140C8A790();   // 0x0000000140C8A790

inline Panel_140C8A140* FindItemList_140C8A140(Panel_140C8A140* pRoot)
{
    Panel_140C8A140* pChild = (Panel_140C8A140*)UI_FindDescendantByName(pRoot, "ItemList");
    if (pChild)
    {
        EnumType_0000000140122310* pExpected = sub_0000000140C39AE0();
        for (EnumType_0000000140122310* pType = pChild->type(); pType; pType = pType->pBase)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// Remembers the loot filter panel and its rule list, finds its own item list and hands the rule list on to it.
// 0x0000000140C8A140
void sub_0000000140C8A140(Panel_140C8A140* pThis)
{
    pThis->p168 = (Panel_140C8A140*)sub_0000000140C8A790();
    pThis->p170 = pThis->p168->p168;
    pThis->pItemList = FindItemList_140C8A140(pThis);
    if (pThis->pItemList)
        pThis->pItemList->p200 = pThis->p168->p168;
}
