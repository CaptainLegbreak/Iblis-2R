// iblis: std:c++17
struct TypeInfo_140CBA640
{
    char unk0x00[0x10];
    const TypeInfo_140CBA640* pParent;   // 0x10
};
struct WidgetType;
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs returns the class's type descriptor, which this caller compares against

struct Element_140CBA640
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual const TypeInfo_140CBA640* GetType();   // 0x58
    virtual void v12();                            // 0x60
    virtual float GetProgress(int nIndex);         // 0x68
    virtual bool IsDone();                         // 0x70
};

struct Widget
{
    void* virtualTable;
    const char* name;
    char unk0x10[0x40];
    bool active;                                 // 0x50
    Widget** begin;                                // 0x58
    unsigned long long count;                      // 0x60
};
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0
Element_140CBA640* sub_0000000140CBA640(Widget* pRoot);   // 0x0000000140CBA640
struct Control;
void sub_00000001405FE7B0(Control* pControl);   // 0x00000001405FE7B0

struct Node_140CB8E60
{
    virtual void v0(); virtual void v1();
    virtual void Refresh();                        // 0x10
};
struct Button_140CB8E60
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual const TypeInfo_140CBA640* GetType();   // 0x58
};

// 0x0000000140CB8E60
void sub_0000000140CB8E60(Widget* pRoot)
{
    Element_140CBA640* pScroll = sub_0000000140CBA640(pRoot);
    if (pScroll && (pScroll->GetProgress(0) > 0.99f || pScroll->IsDone())) {
        Widget* pAccept = UI_FindDescendantByName(pRoot, "Accept");
        if (pAccept) {
            const TypeInfo_140CBA640* pType = reinterpret_cast<const TypeInfo_140CBA640*>(sub_00000001405FC760());
            for (const TypeInfo_140CBA640* p = reinterpret_cast<Button_140CB8E60*>(pAccept)->GetType(); p; p = p->pParent) {
                if (p == pType) {
                    reinterpret_cast<char*>(pAccept)[0x57A] = 0;
                    sub_00000001405FE7B0(reinterpret_cast<Control*>(pAccept));
                    break;
                }
            }
        }
    }
    if (pRoot->active) {
        Widget** pEnd = pRoot->begin + pRoot->count;
        for (Widget** it = pRoot->begin; it != pEnd; ++it) {
            if ((*it)->active)
                reinterpret_cast<Node_140CB8E60*>(*it)->Refresh();
        }
    }
}
