unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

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
    virtual WidgetType* type() = 0;    // 0x58
    char pad008[0x57A - 8];
    bool b57A;                         // 0x57A
};
struct Panel_140D3BE70;
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs this caller compares the returned type pointer with each ancestor of the widget's type
struct Control;
void sub_000000014066E050(Control* pObject);   // 0x000000014066E050
void sub_0000000140675870(Panel_140D3BE70* pPanel);   // 0x0000000140675870
// iblis: differs the original tail-calls it with the panel still in rcx (mov rcx,rsi before the jmp), so the panel is passed on

inline void OpenTooltips_140D3BE70()
{
    auto action = sub_00000001400649B0("penPanel", 0xaf64024c86022d1eull);
    auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "TooltipsPanel", 0xE);
    m.flag = true;
    if (g_0000000141EF6910)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}

// 0x0000000140D3BE70
void sub_0000000140D3BE70(Panel_140D3BE70* pPanel)
{
    Widget* pAccept = UI_FindDescendantByName((Widget*)pPanel, "Accept");
    if (pAccept)
    {
        WidgetType* pWanted = sub_000000014066C0A0();
        for (WidgetType* pType = pAccept->type(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
            {
                pAccept->b57A = true;
                sub_000000014066E050((Control*)pAccept);
                break;
            }
        }
    }
    OpenTooltips_140D3BE70();
    sub_0000000140675870(pPanel);
}
