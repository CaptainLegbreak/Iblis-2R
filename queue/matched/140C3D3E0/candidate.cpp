// Closes the QuestLogSpeechPanel, clears its open flag, and when this panel's LongDescription is a text widget
// turns on its two flags (slots 0x48 and 0x50).
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xD0];bool bClosing;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern char g_0000000141DBBC24;   // 0x0000000141DBBC24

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
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

inline Widget* FindTyped_140C3D3E0(D2Object140CB0CD0Strc* pPanel, const char* szName)
{
    Widget* pChild = (Widget*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)pPanel, szName));
    if (pChild)
    {
        WidgetType* pWanted = sub_00000001406063D0();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

// 0x0000000140C3D3E0
void sub_0000000140C3D3E0(D2Object140CB0CD0Strc* pPanel)
{
    auto action = sub_000000014005FAB0("nloadPanel", 0xaf64084c86023750ull);
    auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "QuestLogSpeechPanel", 0x14);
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
    g_0000000141DBBC24 = 0;
    Widget* pText = FindTyped_140C3D3E0(pPanel, "LongDescription");
    if (pText)
    {
        pText->SetFlag48(true);
        pText->SetFlag50(true);
    }
}
