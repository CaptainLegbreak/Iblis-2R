// iblis: std:c++17
struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;   // 0x10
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
    virtual WidgetType* type() = 0;   // 0x58
};

struct Slot_140CB5620
{
    char unk000[0x840];
    Widget* pSpriteContainer;               // 0x840
    Widget* pSprite;                        // 0x848
    Widget* pText;                          // 0x850
    Widget* pTimestamp;                     // 0x858
    Widget* pSpawnerName;                   // 0x860

    bool sub_0000000140CB5620(Widget* pRoot, bool bDetails);
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrappers ignore it
WidgetType* sub_0000000140666BF0();   // 0x0000000140666BF0
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80

inline Widget* FindText(Widget* pRoot, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pRoot, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_0000000140675C90();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}
inline Widget* FindContainer(Widget* pRoot, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pRoot, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_0000000140666BF0();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}
inline Widget* FindSprite(Widget* pRoot, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pRoot, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_000000014066BE80();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// Finds an item slot's widgets under a root by name; true when all that it needs are there.
// 0x0000000140CB5620
bool Slot_140CB5620::sub_0000000140CB5620(Widget* pRoot, bool bDetails)
{
    pText = FindText(pRoot, "ItemSlotText");
    if (bDetails)
    {
        pTimestamp = FindText(pRoot, "ItemSlotTimestamp");
        pSpawnerName = FindText(pRoot, "ItemSlotSpawnerName");
    }
    pSpriteContainer = FindContainer(pRoot, "ItemSpriteContainer");
    pSprite = FindSprite(pSpriteContainer, "ItemSprite");
    return pText && pSpriteContainer && pSprite && (!bDetails || pTimestamp);
}
