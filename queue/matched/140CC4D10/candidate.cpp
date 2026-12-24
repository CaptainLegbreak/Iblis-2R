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
extern void* g_0000000141C34980;   // 0x0000000141C34980
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x00000001405F7CC0
WidgetType* sub_00000001406120A0(); // 0x1406120A0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
void sub_00000001406172E0(Widget* pThis, bool bValue);   // 0x00000001406172E0
// iblis: differs this caller passes the widget it found and a one-byte true; the tree's one declaration has char* and int

// Clears the shared input text, then, when the "InputText" child is a text input, sets its flag.
// 0x0000000140CC4D10
void sub_0000000140CC4D10(Widget* pRoot)
{
    ((String_1400357E0*)((char*)&g_0000000141C34980))->assign("", 0);
    Widget* pChild = UI_FindDescendantByName(pRoot, "InputText");
    if (pChild) {
        WidgetType* pExpected = sub_00000001406120A0();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent) {
            if (pType == pExpected) {
                sub_00000001406172E0(pChild, true);
                return;
            }
        }
    }
}
