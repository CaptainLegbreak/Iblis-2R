// iblis: std:c++17
struct TypeInfo_140D3DA50
{
    char unk0x00[0x10];
    const TypeInfo_140D3DA50* pParent;   // 0x10
};
struct WidgetType;
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs returns the class's type descriptor, which this caller compares against

struct Widget;
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
struct Control;
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050

struct Button_140CF3A20
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual const TypeInfo_140D3DA50* GetType();   // 0x58
};

// Enables or disables the named button when it is a button: only a change of state is applied.
__forceinline void SetButtonEnabled_140CF3A20(Widget* pRoot, const char* szName, bool bEnable)
{
    Widget* pButton = UI_FindDescendantByName(pRoot, szName);
    if (!pButton)
        return;
    const TypeInfo_140D3DA50* pType = reinterpret_cast<const TypeInfo_140D3DA50*>(sub_000000014066C0A0());
    for (const TypeInfo_140D3DA50* p = reinterpret_cast<Button_140CF3A20*>(pButton)->GetType(); p; p = p->pParent)
    {
        if (p == pType)
        {
            bool& bDisabled = reinterpret_cast<bool*>(pButton)[0x57A];
            if (bEnable)
            {
                if (bDisabled)
                {
                    bDisabled = false;
                    sub_000000014066E0F0(reinterpret_cast<Control*>(pButton));
                }
            }
            else if (!bDisabled)
            {
                bDisabled = true;
                sub_000000014066E050(reinterpret_cast<Control*>(pButton));
            }
            return;
        }
    }
}

// Enables or disables the Accept and Cancel buttons together.
// 0x0000000140CF3A20
void sub_0000000140CF3A20(Widget* pRoot, bool bEnable)
{
    SetButtonEnabled_140CF3A20(pRoot, "AcceptButton", bEnable);
    SetButtonEnabled_140CF3A20(pRoot, "CancelButton", bEnable);
}
