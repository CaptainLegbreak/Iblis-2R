unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_0000000140164C60();   // 0x0000000140164C60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// Closes the UI switcher panel when a controller is in use, or runs the other cancel handler when not.
// 0x0000000140C57940
void sub_0000000140C57940()
{
    if (g_0000000141DCF25F)
    {
        auto action = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
        auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        Message m;
        m.data = nullptr;
        m.flag = true;
        m.target = target;
        m.action = action;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "UISwitcher", 0xb);
        m.flag = true;
        if (g_0000000141E076A8)
        {
            using Dispatch = void (*)(UI*, Message*);
            reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
        }
        if (m.data)
        {
            using Free = void (*)(void*, void*);
            auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
            reinterpret_cast<Free>((*a)[4])(a, m.data);
        }
    }
    else
        sub_0000000140164C60();
}
