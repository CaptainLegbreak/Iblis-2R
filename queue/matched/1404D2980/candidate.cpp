unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// Dispatches the message through the UI manager and frees its data.
inline void Send_1404D2980(Message* pMessage)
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

// Closes the online-play dialog, unloads the main menu and opens the character creation panel.
// 0x00000001404D2980
void sub_00000001404D2980()
{
    auto action1 = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
    auto target1 = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Message m1;
    m1.data = nullptr;
    m1.flag = true;
    m1.target = target1;
    m1.action = action1;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m1), "OnlinePlayModeModal", 0x14);
    m1.flag = true;
    Send_1404D2980(&m1);

    auto action2 = sub_00000001400649B0("nloadPanel", 0xaf64084c86023750ull);
    auto target2 = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Message m2;
    m2.data = nullptr;
    m2.flag = true;
    m2.target = target2;
    m2.action = action2;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m2), "MainMenuPanel", 0xe);
    m2.flag = true;
    Send_1404D2980(&m2);

    auto action3 = sub_00000001400649B0("penExclusivePanel", 0xaf64024c86022d1eull);
    auto target3 = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Message m3;
    m3.data = nullptr;
    m3.flag = true;
    m3.target = target3;
    m3.action = action3;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m3), "CharacterCreatePanel", 0x15);
    m3.flag = true;
    Send_1404D2980(&m3);
}
