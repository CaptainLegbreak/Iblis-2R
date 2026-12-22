// iblis: std:c++17
struct TypeInfo_140D3DA50
{
    char unk0x00[0x10];
    const TypeInfo_140D3DA50* pParent;   // 0x10
};
struct WidgetType;
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs returns the class's type descriptor, which this caller compares against

struct Element_140D3DA50
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual const TypeInfo_140D3DA50* GetType();   // 0x58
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
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
Element_140D3DA50* sub_0000000140D3DA50(Widget* pRoot);   // 0x0000000140D3DA50
struct Control;
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0

struct Node_140D3C270
{
    virtual void v0(); virtual void v1();
    virtual void Refresh();                        // 0x10
};
struct Button_140D3C270
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual const TypeInfo_140D3DA50* GetType();   // 0x58
};

// 0x0000000140D3C270
void sub_0000000140D3C270(Widget* pRoot)
{
    Element_140D3DA50* pScroll = sub_0000000140D3DA50(pRoot);
    if (pScroll && (pScroll->GetProgress(0) > 0.99f || pScroll->IsDone())) {
        Widget* pAccept = UI_FindDescendantByName(pRoot, "Accept");
        if (pAccept) {
            const TypeInfo_140D3DA50* pType = reinterpret_cast<const TypeInfo_140D3DA50*>(sub_000000014066C0A0());
            for (const TypeInfo_140D3DA50* p = reinterpret_cast<Button_140D3C270*>(pAccept)->GetType(); p; p = p->pParent) {
                if (p == pType) {
                    reinterpret_cast<char*>(pAccept)[0x57A] = 0;
                    sub_000000014066E0F0(reinterpret_cast<Control*>(pAccept));
                    break;
                }
            }
        }
    }
    if (pRoot->active) {
        Widget** pEnd = pRoot->begin + pRoot->count;
        for (Widget** it = pRoot->begin; it != pEnd; ++it) {
            if ((*it)->active)
                reinterpret_cast<Node_140D3C270*>(*it)->Refresh();
        }
    }
}
