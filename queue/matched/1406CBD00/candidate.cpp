unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// Dispatches the message through the UI manager and frees its data.
inline void Send_1406CBD00(Message* pMessage)
{
    if (g_0000000141EF6910)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, pMessage);
    }
    if (pMessage->data)
    {
        using Free = void (*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, pMessage->data);
    }
}

struct Widget
{
    char aUnk00[0x51];
    bool visible;                           // 0x51
};
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
bool sub_00000001400BD230(bool bFlag);   // 0x00000001400BD230
void* sub_00000001406ACEE0();   // 0x00000001406ACEE0
void sub_00000001406AD060(void*);   // 0x00000001406AD060
int sub_00000001407C5B00();   // 0x00000001407C5B00
struct Registry_140C062C0
{
    char aUnk000000[0x51641A];
    bool bConsolePlayPending;               // 0x51641A
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Child_1406CBD00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();                  // 0x10

    char aUnk08[0x50 - 0x08];
    bool bActive;                           // 0x50
};

struct MainMenu_1406CBD00
{
    char aUnk000[0x50];
    bool bActive;                           // 0x50
    char aUnk051[0x58 - 0x51];
    Child_1406CBD00** pChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
    char aUnk068[0x190 - 0x68];
    int nMode;                              // 0x190

    void Update();
    void SetMode(int nMode);                // 0x00000001406CBE60
    void Refresh();                         // 0x00000001406CC100
};

// Main menu update: follows the current mode, ticks the menu, refreshes when asked, opens console play when it is
// pending and nothing blocks it, then updates the active children.
// 0x00000001406CBD00
void MainMenu_1406CBD00::Update()
{
    int nCurrent = sub_00000001407C5B00();
    if (nMode != nCurrent)
        SetMode(nCurrent);
    sub_00000001406AD060(sub_00000001406ACEE0());
    if (sub_00000001400BD230(false))
        Refresh();
    if (sub_00000001400BD230(false) && sub_0000000140C062C0()->bConsolePlayPending)
    {
        Widget* pBlocking;
        if (!g_0000000141EF6910 || (pBlocking = sub_000000014068FC60(g_0000000141EF6910, "BlockingPanel")) == nullptr || !pBlocking->visible)
        {
            UI* pUI = g_0000000141EF6910;
            auto action = sub_00000001400649B0("onsolePlay", 0xaf63fe4c86022652ull);
            auto target = sub_00000001400649B0("ainMenuHD", 0xaf64004c860229b8ull);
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
                    auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
                    reinterpret_cast<Free>((*a)[4])(a, m.data);
                }
            }
        }
    }
    if (bActive)
    {
        Child_1406CBD00** pEnd = pChildren + nChildren;
        for (Child_1406CBD00** p = pChildren; p != pEnd; ++p)
        {
            if ((*p)->bActive)
                (*p)->Update();
        }
    }
}
