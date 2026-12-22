// iblis: std:c++17
#include <memory>
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141A87F18[]; // 0x0000000141A87F18

// Dispatches the message through the UI manager and frees its data.
inline void Send_140D2DEF0(Message* pMessage)
{
    if (g_0000000141EF6910)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, pMessage);
    }
    if (pMessage->data)
    {
        using Free = void (*)(void*, void*);
        auto a = reinterpret_cast<void***>(g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, pMessage->data);
    }
}

// The play panel's tab event.
struct TabEvent_140D2DEF0
{
    void* pVtbl;
    unsigned long long nType;               // 0x08
    int nTab;                               // 0x10
    const char* szLobby;                    // 0x18
    char aUnk20[0x40 - 0x20];
    bool bOpenLobby;                        // 0x40
};

struct Widget
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual unsigned long long GetType();   // 0x58
};
void sub_0000000140D2E320(Widget* pPanel, int nTab);   // 0x0000000140D2E320

// Play panel tab event: when the event is meant for this panel, switches to its tab and, when asked, opens the console
// lobby sub panel with the event's lobby name.
// 0x0000000140D2DEF0
void sub_0000000140D2DEF0(Widget* pPanel, std::shared_ptr<TabEvent_140D2DEF0> pEvent)
{
    if (pPanel)
    {
        TabEvent_140D2DEF0* p = pEvent.get();
        if (p && pPanel->GetType() == p->nType)
        {
            sub_0000000140D2E320(pPanel, p->nTab);
            if (p->bOpenLobby)
            {
                auto action = sub_00000001400649B0("penPlaySubPanel", 0xaf64024c86022d1eull);
                auto target = sub_00000001400649B0("onsoleLobby", 0xaf63fe4c86022652ull);
                const char* szLobby = p->szLobby;
                Message m;
                m.data = nullptr;
                m.flag = true;
                m.target = target;
                m.action = action;
                if (szLobby)
                {
                    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), szLobby, strlen(szLobby) + 1);
                    m.flag = true;
                }
                Send_140D2DEF0(&m);
            }
        }
    }
}
