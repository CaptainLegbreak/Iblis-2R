// Closes the QuestLogSpeechPanel, clears its open flag, and when this panel's LongDescription is a text widget
// turns on its two flags (slots 0x48 and 0x50).
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xD0];bool bClosing;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern char g_0000000141EAAFFC;   // 0x0000000141EAAFFC

struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetFlag48(bool b);         // +0x48
    virtual void SetFlag50(bool b);         // +0x50
    virtual WidgetType* GetType();          // +0x58
};
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

inline Widget* FindTyped_140CB8620(D2Object140D33A80Strc* pPanel, const char* szName)
{
    Widget* pChild = (Widget*)((void*)UI_FindDescendantByName((Object_0000000140667550*)pPanel, szName));
    if (pChild)
    {
        WidgetType* pWanted = sub_0000000140675C90();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

// 0x0000000140CB8620
void sub_0000000140CB8620(D2Object140D33A80Strc* pPanel)
{
    auto action = sub_00000001400649B0("nloadPanel", 0xaf64084c86023750ull);
    auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "QuestLogSpeechPanel", 0x14);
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
    g_0000000141EAAFFC = 0;
    Widget* pText = FindTyped_140CB8620(pPanel, "LongDescription");
    if (pText)
    {
        pText->SetFlag48(true);
        pText->SetFlag50(true);
    }
}
