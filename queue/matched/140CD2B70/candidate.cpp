unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
void sub_00000001401A0170();   // 0x00000001401A0170
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// Closes the UI switcher panel when a controller is in use, or runs the other cancel handler when not.
// 0x0000000140CD2B70
void sub_0000000140CD2B70()
{
    if (g_0000000141EBE4B7)
    {
        auto action = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
        auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Message m;
        m.data = nullptr;
        m.flag = true;
        m.target = target;
        m.action = action;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "UISwitcher", 0xb);
        m.flag = true;
        if (g_0000000141EF6910)
        {
            using Dispatch = void (*)(UI*, Message*);
            reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
        }
        if (m.data)
        {
            using Free = void (*)(void*, void*);
            auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
            reinterpret_cast<Free>((*a)[4])(a, m.data);
        }
    }
    else
        sub_00000001401A0170();
}
