struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;                     // 0x10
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
    virtual WidgetType* type() = 0;
};
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_000000014060C380(); // 0x14060C380
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
WidgetType* sub_00000001405FC540(); // 0x1405FC540
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

inline Widget* CastSparkle_1401AA1F0(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pExpected = sub_000000014060C380();
        WidgetType* pType = pWidget->type();
        while (pType && pType != pExpected)
            pType = pType->parent;
        if (pType)
            return pWidget;
    }
    return nullptr;
}

inline Widget* CastImage_1401AA1F0(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pExpected = sub_00000001405FC540();
        WidgetType* pType = pWidget->type();
        while (pType && pType != pExpected)
            pType = pType->parent;
        if (pType)
            return pWidget;
    }
    return nullptr;
}

struct Panel_1401AA1F0
{
    char aUnk000[0x198];
    Widget* apSparkles[5];                  // 0x198
    Widget* apNumbers[5];                   // 0x1C0

    void BindSlots();
};

// Finds the five sparkle animations ("Sparkle1".."Sparkle5") and the five number images ("Number1".."Number5").
// 0x00000001401AA1F0
void Panel_1401AA1F0::BindSlots()
{
    char szSparkle[] = "SparkleN";
    char szNumber[] = "NumberN";
    for (int i = 0; i < 5; ++i)
    {
        szSparkle[7] = (char)('1' + i);
        apSparkles[i] = CastSparkle_1401AA1F0((Widget*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)((D2Object140CB0CD0Strc*)this), szSparkle)));
        szNumber[6] = (char)('1' + i);
        apNumbers[i] = CastImage_1401AA1F0((Widget*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)((D2Object140CB0CD0Strc*)this), szNumber)));
    }
}
