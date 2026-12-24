unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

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
struct Panel_140CB8A60;
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs this caller compares the returned type pointer with each ancestor of the widget's type
struct Control;
void sub_00000001405FE710(Control* pObject);   // 0x00000001405FE710
void sub_0000000140605FC0(Panel_140CB8A60* pPanel);   // 0x0000000140605FC0
// iblis: differs the original tail-calls it with the panel still in rcx (mov rcx,rsi before the jmp), so the panel is passed on

inline void OpenTooltips_140CB8A60()
{
    auto action = sub_000000014005FAB0("penPanel", 0xaf64024c86022d1eull);
    auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "TooltipsPanel", 0xE);
    m.flag = true;
    if (g_0000000141E076A8)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}

// 0x0000000140CB8A60
void sub_0000000140CB8A60(Panel_140CB8A60* pPanel)
{
    Widget* pAccept = UI_FindDescendantByName((Widget*)pPanel, "Accept");
    if (pAccept)
    {
        WidgetType* pWanted = sub_00000001405FC760();
        for (WidgetType* pType = pAccept->type(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
            {
                pAccept->b57A = true;
                sub_00000001405FE710((Control*)pAccept);
                break;
            }
        }
    }
    OpenTooltips_140CB8A60();
    sub_0000000140605FC0(pPanel);
}
