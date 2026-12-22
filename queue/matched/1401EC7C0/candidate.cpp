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
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_000000014067BD20(); // 0x14067BD20
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
WidgetType* sub_000000014066BE80(); // 0x14066BE80
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

inline Widget* CastSparkle_1401EC7C0(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pExpected = sub_000000014067BD20();
        WidgetType* pType = pWidget->type();
        while (pType && pType != pExpected)
            pType = pType->parent;
        if (pType)
            return pWidget;
    }
    return nullptr;
}

inline Widget* CastImage_1401EC7C0(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pExpected = sub_000000014066BE80();
        WidgetType* pType = pWidget->type();
        while (pType && pType != pExpected)
            pType = pType->parent;
        if (pType)
            return pWidget;
    }
    return nullptr;
}

struct Panel_1401EC7C0
{
    char aUnk000[0x198];
    Widget* apSparkles[5];                  // 0x198
    Widget* apNumbers[5];                   // 0x1C0

    void BindSlots();
};

// Finds the five sparkle animations ("Sparkle1".."Sparkle5") and the five number images ("Number1".."Number5").
// 0x00000001401EC7C0
void Panel_1401EC7C0::BindSlots()
{
    char szSparkle[] = "SparkleN";
    char szNumber[] = "NumberN";
    for (int i = 0; i < 5; ++i)
    {
        szSparkle[7] = (char)('1' + i);
        apSparkles[i] = CastSparkle_1401EC7C0((Widget*)((void*)UI_FindDescendantByName((Object_0000000140667550*)((D2Object140D33A80Strc*)this), szSparkle)));
        szNumber[6] = (char)('1' + i);
        apNumbers[i] = CastImage_1401EC7C0((Widget*)((void*)UI_FindDescendantByName((Object_0000000140667550*)((D2Object140D33A80Strc*)this), szNumber)));
    }
}
