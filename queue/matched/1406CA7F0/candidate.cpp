unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Widget;
void sub_00000001406678E0(Widget*, void*); // 0x1406678E0

// Dispatches the message through the UI manager and frees its data.
inline void Send_1406CA7F0(Message* pMessage)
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

struct Event_1406CA7F0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
};

struct FriendsPanel_1406CA7F0
{
    void OnEvent(Event_1406CA7F0* pEvent);
    void OnSocialEvent(Event_1406CA7F0* pEvent);   // 0x00000001406CB4E0
    void OnPartyEvent(Event_1406CA7F0* pEvent);    // 0x00000001406CA960
    void OnResolutionChanged();                    // 0x00000001406CC010
};

// Friends list panel events: closes itself when the renderer switches to or from HD and re-lays out on a resolution
// change; social and party events go to their own handlers; anything else to the base handler.
// 0x00000001406CA7F0
void FriendsPanel_1406CA7F0::OnEvent(Event_1406CA7F0* pEvent)
{
    switch (pEvent->nTarget)
    {
    case 0x0de12ed29786f15bull:
    {
        unsigned long long nToHD = sub_00000001400649B0("enderingToHDChanged", 0xaf640f4c86024335ull);
        unsigned long long nAction = pEvent->nAction;
        if (nAction == nToHD)
        {
            auto action = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
            auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
            Message m;
            m.data = nullptr;
            m.flag = true;
            m.target = target;
            m.action = action;
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "FriendsListPanel", 0x11);
            m.flag = true;
            Send_1406CA7F0(&m);
        }
        else if (nAction == sub_00000001400649B0("esolutionChanged", 0xaf640f4c86024335ull))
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
    sub_00000001406678E0((Widget*)this, pEvent);
}
