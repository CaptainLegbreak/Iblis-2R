unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xD0];bool bClosing;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

static inline void Free_140CC78C0(void* pData)
{
    using Free = void(*)(void*, void*);
    auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
    reinterpret_cast<Free>((*a)[4])(a, pData);
}

static inline void Dispatch_140CC78C0(UI* pUI, Message& m)
{
    using Dispatch = void(*)(UI*, Message*);
    reinterpret_cast<Dispatch>(pUI->table[4])(pUI, &m);
}

// Tells the character select screen to reload its characters, the HD main menu to refresh the character info, and
// the panel manager to close the rename character dialog.
// 0x0000000140CC78C0
void sub_0000000140CC78C0()
{
    auto action1 = sub_000000014005FAB0("eloadCharacters", 0xaf640f4c86024335ull);
    auto target1 = sub_000000014005FAB0("haracterSelect", 0xaf63fe4c86022652ull);
    UI* pUI = g_0000000141E076A8;
    Message m1;
    m1.data = nullptr;
    m1.flag = true;
    m1.target = target1;
    m1.action = action1;
    if (pUI)
    {
        Dispatch_140CC78C0(pUI, m1);
        if (m1.data)
            Free_140CC78C0(m1.data);
        pUI = g_0000000141E076A8;
    }

    auto action2 = sub_000000014005FAB0("pdateCharacterInfo", 0xaf64084c86023750ull);
    auto target2 = sub_000000014005FAB0("ainMenuHD", 0xaf64004c860229b8ull);
    Message m2;
    m2.data = nullptr;
    m2.flag = true;
    m2.target = target2;
    m2.action = action2;
    if (pUI)
    {
        Dispatch_140CC78C0(pUI, m2);
        if (m2.data)
            Free_140CC78C0(m2.data);
    }

    auto action3 = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
    auto target3 = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Message m3;
    m3.data = nullptr;
    m3.flag = true;
    m3.target = target3;
    m3.action = action3;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m3), "RenameCharacterModal", 0x15);
    m3.flag = true;
    if (g_0000000141E076A8)
        Dispatch_140CC78C0(g_0000000141E076A8, m3);
    if (m3.data)
        Free_140CC78C0(m3.data);
}
