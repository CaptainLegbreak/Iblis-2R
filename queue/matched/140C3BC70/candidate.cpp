// A widget's type: its parent type at 0x10.
struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;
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

void sub_0000000140C3DA50(char* pBuffer, const char* pFormat, ...);   // 0x0000000140C3DA50
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
Widget* UI_FindDescendantByName(Widget* pRoot, const char* pName);   // 0x00000001405F7CC0
WidgetType* sub_0000000140C7EA00();   // 0x0000000140C7EA00
// iblis: differs this caller compares the returned type pointer with each ancestor type of the widget; the void declaration elsewhere ignores the return value

// Finds the child named "Quest<n>" and returns it if its type is the quest widget type or derives from it, otherwise null.
// 0x0000000140C3BC70
Widget* sub_0000000140C3BC70(Widget* pRoot, int nQuest)
{
    char szName[32];
    sub_0000000140C3DA50(szName, "Quest%d", nQuest);
    Widget* pWidget = UI_FindDescendantByName(pRoot, szName);
    if (pWidget)
    {
        WidgetType* pQuestType = sub_0000000140C7EA00();
        for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
        {
            if (pType == pQuestType)
                return pWidget;
        }
    }
    return 0;
}
