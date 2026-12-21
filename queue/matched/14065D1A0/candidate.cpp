unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xB0];bool bInputHandled;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
// iblis: differs only the input-handled flag at 0xB8 is named here
extern char g_0000000141A87F18[]; // 0x0000000141A87F18
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7

// The payload of a controller action message: only the action code is filled in.
struct ControllerAction_14065D1A0
{
    void* pUnk0x00;                         // 0x00
    void* pUnk0x08;                         // 0x08
    int nAction;                            // 0x10
    int nUnk0x14;                           // 0x14
    void* pUnk0x18;                         // 0x18
    void* pUnk0x20;                         // 0x20
    void* pUnk0x28;                         // 0x28
    void* pUnk0x30;                         // 0x30
};

struct Controller_14065D1A0
{
    char unk0x000[0x1A8];
    bool bSendingAction;                    // 0x1A8
};

static __forceinline void SendMessage_14065D1A0(Message& m)
{
    if (g_0000000141EF6910)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>(g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}

// Sends a controller action as a begin/end pair of input messages, then marks the input as handled.
// 0x000000014065D1A0
void sub_000000014065D1A0(Controller_14065D1A0* pThis, int nButton)
{
    if (!g_0000000141EBE4B7)
        return;
    pThis->bSendingAction = true;
    ControllerAction_14065D1A0 action;
    switch (nButton)
    {
    case 0: action.nAction = 0x15; break;
    case 1: action.nAction = 0x16; break;
    case 2: action.nAction = 5; break;
    case 3: action.nAction = 6; break;
    }
    {
        auto nAction = sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull);
        auto nTarget = sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull);
        Message m;
        m.data = nullptr;
        m.target = nTarget;
        m.action = nAction;
        m.flag = false;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), &action, sizeof(action));
        SendMessage_14065D1A0(m);
    }
    {
        auto nAction = sub_00000001400649B0("ontrollerActionEnd", 0xaf63fe4c86022652ull);
        auto nTarget = sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull);
        Message m;
        m.data = nullptr;
        m.target = nTarget;
        m.action = nAction;
        m.flag = false;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), &action, sizeof(action));
        SendMessage_14065D1A0(m);
    }
    if (g_0000000141EF6910)
        g_0000000141EF6910->bInputHandled = true;
    pThis->bSendingAction = false;
}
