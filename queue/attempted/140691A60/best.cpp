unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141A87F18[]; // 0x0000000141A87F18

// Dispatches the message through the UI manager and frees its data.
inline void Send_140691A60(Message* pMessage)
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
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_140691A60
{
    Initializer_140691A60()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Child_140691A60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Hide();                    // 0x38

    char aUnk08[0x50 - 0x08];
    bool bActive;                           // 0x50
};

struct Modal_140691A60
{
    char aUnk000[0x58];
    Child_140691A60** pChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
    char aUnk068[0x178 - 0x68];
    int n178;                               // 0x178
    char aUnk17C[0x180 - 0x17C];
    void* p180;                             // 0x180
    char aUnk188[0x1B8 - 0x188];
    int nState;                             // 0x1B8

    void Close();
};

// Closes the modal: releases its hold on the UI, closes the confirmation modal when it was showing, clears its state
// and hides the active children.
// 0x0000000140691A60
void Modal_140691A60::Close()
{
    static Initializer_140691A60 s_tInit;
    --*(int*)g_0000000141F8A0E0;
    if (nState == 2)
    {
        auto action = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
        auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Message m;
        m.data = nullptr;
        m.flag = true;
        m.target = target;
        m.action = action;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "ConfirmationModal", 0x12);
        m.flag = true;
        Send_140691A60(&m);
    }
    nState = 0;
    n178 = 0;
    p180 = nullptr;
    Child_140691A60** pEnd = pChildren + nChildren;
    for (Child_140691A60** p = pChildren; p != pEnd; ++p)
    {
        if ((*p)->bActive)
            (*p)->Hide();
    }
}
