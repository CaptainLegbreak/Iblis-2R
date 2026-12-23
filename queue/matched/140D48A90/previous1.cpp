struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget {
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
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern char g_0000000141D23BA0[];   // 0x0000000141D23BA0
// iblis: differs legacy source spelling; ABI-identical to the verified type
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x0000000140667600
WidgetType* sub_0000000140681A50(); // 0x140681A50
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
void sub_0000000140686CC0(Widget* pThis, bool bValue);   // 0x0000000140686CC0
// iblis: differs this caller passes the widget it found and a one-byte true; the tree's one declaration has char* and int

// Clears the shared input text, then, when the "InputText" child is a text input, sets its flag.
// 0x0000000140D48A90
void sub_0000000140D48A90(Widget* pRoot)
{
    sub_0000000140069E00(g_0000000141D23BA0, g_00000001415F6C40, 0);
    Widget* pChild = UI_FindDescendantByName(pRoot, "InputText");
    if (pChild) {
        WidgetType* pExpected = sub_0000000140681A50();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent) {
            if (pType == pExpected) {
                sub_0000000140686CC0(pChild, true);
                return;
            }
        }
    }
}
