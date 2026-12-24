unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Widget;
void sub_00000001405F7FA0(Widget*, void*); // 0x1405F7FA0

// Dispatches the message through the UI manager and frees its data.
inline void Send_14065ADF0(Message* pMessage)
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

struct Event_14065ADF0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
};

struct FriendsPanel_14065ADF0
{
    void OnEvent(Event_14065ADF0* pEvent);
    void OnSocialEvent(Event_14065ADF0* pEvent);   // 0x000000014065BAE0
    void OnPartyEvent(Event_14065ADF0* pEvent);    // 0x000000014065AF60
    void OnResolutionChanged();                    // 0x000000014065C5F0
};

// Friends list panel events: closes itself when the renderer switches to or from HD and re-lays out on a resolution
// change; social and party events go to their own handlers; anything else to the base handler.
// 0x000000014065ADF0
void FriendsPanel_14065ADF0::OnEvent(Event_14065ADF0* pEvent)
{
    switch (pEvent->nTarget)
    {
    case 0x0de12ed29786f15bull:
    {
        unsigned long long nToHD = sub_000000014005FAB0("enderingToHDChanged", 0xaf640f4c86024335ull);
        unsigned long long nAction = pEvent->nAction;
        if (nAction == nToHD)
        {
            auto action = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
            auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
            Message m;
            m.data = nullptr;
            m.flag = true;
            m.target = target;
            m.action = action;
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "FriendsListPanel", 0x11);
            m.flag = true;
            Send_14065ADF0(&m);
        }
        else if (nAction == sub_000000014005FAB0("esolutionChanged", 0xaf640f4c86024335ull))
        {
            OnResolutionChanged();
        }
        return;
    }
    case 0x4ae067c6248b6042ull:
        OnSocialEvent(pEvent);
        return;
    case 0x8d306b3049947355ull:
        OnPartyEvent(pEvent);
        return;
    }
    sub_00000001405F7FA0((Widget*)this, pEvent);
}
