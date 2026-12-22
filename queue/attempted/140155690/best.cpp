unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141A87F18[]; // 0x0000000141A87F18

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
bool sub_00000001400A03E0(int nId);   // 0x00000001400A03E0
void sub_00000001400A12D0(int nId, bool bValue);   // 0x00000001400A12D0
bool sub_00000001400A3BB0(void* pTable, unsigned long long nHash);   // 0x00000001400A3BB0
void sub_00000001400F8DE0(void*, unsigned long long, bool*); // 0x1400F8DE0

// Dispatches the message through the UI manager and frees its data.
inline void Send_140155690(Message* pMessage)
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

// Opens the UI switcher panel (first setting its flag when option 0x18 or the stored setting asks for it); without
// the new UI, turns option 1 on unless option 8 is set.
// 0x0000000140155690
void sub_0000000140155690()
{
    if (g_0000000141EBE4B7)
    {
        if (sub_00000001400A03E0(0x18) || sub_00000001400A3BB0(g_0000000141EF6918, 0x5c084b9abbd8df60ull))
        {
            bool bValue = true;
            sub_00000001400F8DE0(g_0000000141EF6918, 0x56e7d51bc75d3895ull, &bValue);
        }
        auto action = sub_00000001400649B0("penPanel", 0xaf64024c86022d1eull);
        auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Message m;
        m.data = nullptr;
        m.flag = true;
        m.target = target;
        m.action = action;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "UISwitcher", 0xb);
        m.flag = true;
        Send_140155690(&m);
    }
    else if (!sub_00000001400A03E0(8))
    {
        sub_00000001400A12D0(1, true);
    }
}
