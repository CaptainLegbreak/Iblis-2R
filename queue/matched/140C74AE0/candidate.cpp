unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xD0];bool bClosing;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern char g_0000000141DCF25F; // 0x0000000141DCF25F
extern bool g_0000000141DBBD74; // 0x0000000141DBBD74
extern bool g_0000000141DBBD6C; // 0x0000000141DBBD6C
extern bool g_0000000141E69BDC; // 0x0000000141E69BDC
extern bool g_0000000141E69BDD; // 0x0000000141E69BDD
extern bool g_0000000141E3F697; // 0x0000000141E3F697

struct Child_140C74AE0
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30();
    virtual void Refresh();             // 0x38
    char pad0x08[0x48];
    bool bActive;                       // 0x50
};

struct Owner_140C74AE0
{
    char pad0x00[0x58];
    Child_140C74AE0** ppChildren;       // 0x58
    unsigned long long nChildren;       // 0x60
};

// Clears the panel flags, closes the paladin aura panel when one is shown, then refreshes every active child.
// 0x0000000140C74AE0
void sub_0000000140C74AE0(Owner_140C74AE0* pThis)
{
    char bShown = g_0000000141DCF25F;
    g_0000000141DBBD74 = false;
    g_0000000141DBBD6C = false;
    g_0000000141E69BDC = false;
    g_0000000141E69BDD = false;
    g_0000000141E3F697 = false;
    if (bShown)
    {
        auto action = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
        auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        Message m;
        m.data = nullptr;
        m.flag = true;
        m.target = target;
        m.action = action;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "PaladinAuraPanel", 0x11);
        m.flag = true;
        if (g_0000000141E076A8)
        {
            using Dispatch = void(*)(UI*, Message*);
            reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
        }
        if (m.data)
        {
            using Free = void(*)(void*, void*);
            auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
            reinterpret_cast<Free>((*a)[4])(a, m.data);
        }
    }
    for (Child_140C74AE0** pp = pThis->ppChildren, **ppEnd = pp + pThis->nChildren; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Refresh();
    }
}
