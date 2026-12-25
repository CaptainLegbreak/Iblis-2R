unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// Dispatches the message through the UI manager and frees its data.
inline void Send_14065C2F0(Message* pMessage)
{
    if (g_0000000141E076A8)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, pMessage);
    }
    if (pMessage->data)
    {
        using Free = void (*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
        reinterpret_cast<Free>((*a)[4])(a, pMessage->data);
    }
}

struct Widget
{
    char aUnk00[0x51];
    bool visible;                           // 0x51
};
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
bool sub_00000001400A62C0(bool bFlag);   // 0x00000001400A62C0
void* sub_000000014063D720();   // 0x000000014063D720
void sub_000000014063D8A0(void*);   // 0x000000014063D8A0
int sub_00000001407550B0();   // 0x00000001407550B0
struct Registry_140B8B7B0
{
    char aUnk000000[0x515F49];
    bool bJoinSessionPending;               // 0x515F49
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct Child_14065C2F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();                  // 0x10

    char aUnk08[0x50 - 0x08];
    bool bActive;                           // 0x50
};

struct Bar_14065C440
{
    void SetStatus(int nNewStatus);   // 0x000000014065C440
};
struct MainMenu_14065C2F0
{
    char aUnk000[0x50];
    bool bActive;                           // 0x50
    char aUnk051[0x58 - 0x51];
    Child_14065C2F0** pChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
    char aUnk068[0x190 - 0x68];
    int nMode;                              // 0x190

    void Update();
    void SetMode(int nMode) { reinterpret_cast<Bar_14065C440*>(this)->SetStatus(nMode); }
    void Refresh();                         // 0x000000014065C6E0
};

// Main menu update: follows the current mode, ticks the menu, refreshes when asked, opens console play when it is
// pending and nothing blocks it, then updates the active children.
// 0x000000014065C2F0
void MainMenu_14065C2F0::Update()
{
    int nCurrent = sub_00000001407550B0();
    if (nMode != nCurrent)
        SetMode(nCurrent);
    sub_000000014063D8A0(sub_000000014063D720());
    if (sub_00000001400A62C0(false))
        Refresh();
    if (sub_00000001400A62C0(false) && sub_0000000140B8B7B0()->bJoinSessionPending)
    {
        Widget* pBlocking;
        if (!g_0000000141E076A8 || (pBlocking = sub_0000000140620140(g_0000000141E076A8, "BlockingPanel")) == nullptr || !pBlocking->visible)
        {
            UI* pUI = g_0000000141E076A8;
            auto action = sub_000000014005FAB0("oinSession", 0xaf64074c8602359dull);
            auto target = sub_000000014005FAB0("obby", 0xaf64014c86022b6bull);
            Message m;
            m.data = nullptr;
            m.flag = true;
            m.target = target;
            m.action = action;
            if (pUI)
            {
                using Dispatch = void (*)(UI*, Message*);
                reinterpret_cast<Dispatch>(pUI->table[4])(pUI, &m);
                if (m.data)
                {
                    using Free = void (*)(void*, void*);
                    auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
                    reinterpret_cast<Free>((*a)[4])(a, m.data);
                }
            }
        }
    }
    if (bActive)
    {
        Child_14065C2F0** pEnd = pChildren + nChildren;
        for (Child_14065C2F0** p = pChildren; p != pEnd; ++p)
        {
            if ((*p)->bActive)
                (*p)->Update();
        }
    }
}
