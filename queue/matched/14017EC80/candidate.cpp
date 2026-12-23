struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Message
{
    unsigned long long pVtbl;                   // 0x00
    unsigned long long action;                  // 0x08
    void* data;                                 // 0x10
    bool flag;                                  // 0x18
};
struct UI
{
    void** table;                               // 0x00
};

extern int g_0000000141EDAF68;   // 0x0000000141EDAF68
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern void* g_0000000141EDAF98;   // 0x0000000141EDAF98
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
extern UI* g_0000000141EF6910;                  // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct SlotFlag_0000000141E12221 { bool value; char unknown[15]; };
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221

void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
bool sub_0000000140174AE0(unsigned char nMode);   // 0x0000000140174AE0
void sub_00000001401073B0(unsigned int nSlot);   // 0x00000001401073B0

// Frees the pending buffer and clears its handle; then, in mode 5, calls 0x140174AE0, otherwise asks the
// vendor panel to reset to idle, sets panel state 2 and clears and refreshes the player's slot flag.
// 0x000000014017EC80
bool sub_000000014017EC80(bool bValue)
{
    sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
    g_0000000141EDB0C0 = nullptr;
    unsigned long long nValue = 0;
    sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
    g_0000000141EDAF98 = nullptr;
    if (g_0000000141EDAF68 == 5)
    {
        sub_0000000140174AE0(bValue);
        return true;
    }
    auto target = sub_00000001400649B0("endorPanelMessage", 0xaf640b4c86023c69ull);
    auto action = sub_00000001400649B0("esetToIdle", 0xaf640f4c86024335ull);
    UI* pUI = g_0000000141EF6910;
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.pVtbl = target;
    m.action = action;
    if (pUI)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(pUI->table[4])(pUI, &m);
        if (m.data)
        {
            using Free = void(*)(void*, void*);
            auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
            reinterpret_cast<Free>((*a)[4])(a, m.data);
        }
    }
    unsigned int nIndex = (unsigned int)g_PlayerIndex;
    g_0000000141EDAEA4 = 2;
    g_0000000141E12221[nIndex].value = false;
    sub_00000001401073B0(nIndex);
    return true;
}
