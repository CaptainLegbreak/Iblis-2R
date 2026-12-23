unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xD0];bool bClosing;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7
extern bool g_0000000141EAB14C; // 0x0000000141EAB14C
extern bool g_0000000141EAB07C; // 0x0000000141EAB07C
extern bool g_0000000141F58E4C; // 0x0000000141F58E4C
extern bool g_0000000141F58E4D; // 0x0000000141F58E4D
extern bool g_0000000141F2E907; // 0x0000000141F2E907

struct Child_140CF7880
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30();
    virtual void Refresh();             // 0x38
    char pad0x08[0x48];
    bool bActive;                       // 0x50
};

struct Owner_140CF7880
{
    char pad0x00[0x58];
    Child_140CF7880** ppChildren;       // 0x58
    unsigned long long nChildren;       // 0x60
};

// Clears the panel flags, closes the paladin aura panel when one is shown, then refreshes every active child.
// 0x0000000140CF7880
void sub_0000000140CF7880(Owner_140CF7880* pThis)
{
    char bShown = g_0000000141EBE4B7;
    g_0000000141EAB14C = false;
    g_0000000141EAB07C = false;
    g_0000000141F58E4C = false;
    g_0000000141F58E4D = false;
    g_0000000141F2E907 = false;
    if (bShown)
    {
        auto action = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
        auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Message m;
        m.data = nullptr;
        m.flag = true;
        m.target = target;
        m.action = action;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "PaladinAuraPanel", 0x11);
        m.flag = true;
        if (g_0000000141EF6910)
        {
            using Dispatch = void(*)(UI*, Message*);
            reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
        }
        if (m.data)
        {
            using Free = void(*)(void*, void*);
            auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
            reinterpret_cast<Free>((*a)[4])(a, m.data);
        }
    }
    for (Child_140CF7880** pp = pThis->ppChildren, **ppEnd = pp + pThis->nChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Refresh();
    }
}
