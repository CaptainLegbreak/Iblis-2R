struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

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

extern int g_0000000141DEBCF8;   // 0x0000000141DEBCF8
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern void* g_0000000141DEBD28;   // 0x0000000141DEBD28
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern UI* g_0000000141E076A8;                  // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct SlotFlag_0000000141D22FE1 { bool value; char unknown[15]; };
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1

void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
bool sub_0000000140145E40(unsigned char nMode);   // 0x0000000140145E40
void sub_00000001400E98D0(unsigned int nSlot);   // 0x00000001400E98D0

// Frees the pending buffer and clears its handle; then, in mode 5, calls 0x140145E40, otherwise asks the
// vendor panel to reset to idle, sets panel state 2 and clears and refreshes the player's slot flag.
// 0x000000014014CBB0
bool sub_000000014014CBB0(bool bValue)
{
    sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
    g_0000000141DEBE58 = nullptr;
    unsigned long long nValue = 0;
    sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
    g_0000000141DEBD28 = nullptr;
    if (g_0000000141DEBCF8 == 5)
    {
        sub_0000000140145E40(bValue);
        return true;
    }
    auto target = sub_000000014005FAB0("endorPanelMessage", 0xaf640b4c86023c69ull);
    auto action = sub_000000014005FAB0("esetToIdle", 0xaf640f4c86024335ull);
    UI* pUI = g_0000000141E076A8;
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
            auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
            reinterpret_cast<Free>((*a)[4])(a, m.data);
        }
    }
    unsigned int nIndex = (unsigned int)g_PlayerIndex;
    g_0000000141DEBC34 = 2;
    g_0000000141D22FE1[nIndex].value = false;
    sub_00000001400E98D0(nIndex);
    return true;
}
