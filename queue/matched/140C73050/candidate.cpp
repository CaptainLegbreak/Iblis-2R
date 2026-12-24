// iblis: std:c++17
struct TypeInfo_140CBA640
{
    char unk0x00[0x10];
    const TypeInfo_140CBA640* pParent;   // 0x10
};
struct WidgetType;
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs returns the class's type descriptor, which this caller compares against

struct Widget;
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0
struct Control;
void sub_00000001405FE7B0(Control* pControl);   // 0x00000001405FE7B0
void sub_00000001405FE710(Control* pControl);   // 0x00000001405FE710

struct Button_140C73050
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual const TypeInfo_140CBA640* GetType();   // 0x58
};

// Enables or disables the named button when it is a button: only a change of state is applied.
__forceinline void SetButtonEnabled_140C73050(Widget* pRoot, const char* szName, bool bEnable)
{
    Widget* pButton = UI_FindDescendantByName(pRoot, szName);
    if (!pButton)
        return;
    const TypeInfo_140CBA640* pType = reinterpret_cast<const TypeInfo_140CBA640*>(sub_00000001405FC760());
    for (const TypeInfo_140CBA640* p = reinterpret_cast<Button_140C73050*>(pButton)->GetType(); p; p = p->pParent)
    {
        if (p == pType)
        {
            bool& bDisabled = reinterpret_cast<bool*>(pButton)[0x57A];
            if (bEnable)
            {
                if (bDisabled)
                {
                    bDisabled = false;
                    sub_00000001405FE7B0(reinterpret_cast<Control*>(pButton));
                }
            }
            else if (!bDisabled)
            {
                bDisabled = true;
                sub_00000001405FE710(reinterpret_cast<Control*>(pButton));
            }
            return;
        }
    }
}

// Enables or disables the Accept and Cancel buttons together.
// 0x0000000140C73050
void sub_0000000140C73050(Widget* pRoot, bool bEnable)
{
    SetButtonEnabled_140C73050(pRoot, "AcceptButton", bEnable);
    SetButtonEnabled_140C73050(pRoot, "CancelButton", bEnable);
}
