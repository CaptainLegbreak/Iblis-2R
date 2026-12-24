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

struct Slot_140C38E30
{
    char unk000[0x840];
    Widget* pSpriteContainer;               // 0x840
    Widget* pSprite;                        // 0x848
    Widget* pText;                          // 0x850
    Widget* pTimestamp;                     // 0x858
    Widget* pSpawnerName;                   // 0x860

    bool sub_0000000140C38E30(Widget* pRoot, bool bDetails);
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrappers ignore it
WidgetType* sub_00000001405F72B0();   // 0x00000001405F72B0
WidgetType* sub_00000001405FC540();   // 0x00000001405FC540

inline Widget* FindText(Widget* pRoot, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pRoot, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_00000001406063D0();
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
        WidgetType* pExpected = sub_00000001405F72B0();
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
        WidgetType* pExpected = sub_00000001405FC540();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// Finds an item slot's widgets under a root by name; true when all that it needs are there.
// 0x0000000140C38E30
bool Slot_140C38E30::sub_0000000140C38E30(Widget* pRoot, bool bDetails)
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
