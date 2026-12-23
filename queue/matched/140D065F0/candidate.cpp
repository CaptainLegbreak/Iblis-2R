using U64 = unsigned long long;
U64 sub_00000001400649B0(const char*, U64);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*, const void*, U64);   // 0x00000001406577E0

struct UI;
struct UIVtbl_140D065F0
{
    void* apSlots[4];
    void (*pfnDispatch)(UI* pUI, void* pMessage);
};
struct UI
{
    UIVtbl_140D065F0* pVtbl;
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Heap_140D065F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// A UI message: target and action names (hashed), and a payload it owns.
struct Message_140D065F0
{
    U64 nTarget;            // 0x00
    U64 nAction;            // 0x08
    void* pData;            // 0x10
    bool bOwned;            // 0x18

    Message_140D065F0(const char* szTarget, U64 nTargetSeed, const char* szAction, U64 nActionSeed)
    {
        const U64 nActionValue = sub_00000001400649B0(szAction, nActionSeed);
        const U64 nTargetValue = sub_00000001400649B0(szTarget, nTargetSeed);
        pData = nullptr;
        bOwned = true;
        nTarget = nTargetValue;
        nAction = nActionValue;
    }
    ~Message_140D065F0()
    {
        if (pData)
            reinterpret_cast<Heap_140D065F0*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

struct Child_140D065F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Refresh();     // 0x10

    char a08[0x48];
    bool bVisible;              // 0x50
};

struct Panel_140D065F0
{
    char a00[0x50];
    bool bVisible;                      // 0x50
    char a51[7];
    Child_140D065F0** ppChildren;       // 0x58
    unsigned long long nChildren;       // 0x60
};

// Asks the panel manager to close the controller-reconnect panel (unless a controller is in use), then refreshes
// every visible child of this panel when it is visible.
// 0x0000000140D065F0
void sub_0000000140D065F0(Panel_140D065F0* pPanel)
{
    if (!g_0000000141EBE4B7)
    {
        Message_140D065F0 tMessage("anelManager", 0xAF640D4C86023FCFull, "losePanel", 0xAF63FE4C86022652ull);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tMessage), "ControllerReconnectPanel", 0x19);
        tMessage.bOwned = true;
        UI* pUI = g_0000000141EF6910;
        if (pUI)
            pUI->pVtbl->pfnDispatch(pUI, &tMessage);
    }
    if (pPanel->bVisible)
    {
        Child_140D065F0** ppEnd = pPanel->ppChildren + pPanel->nChildren;
        for (Child_140D065F0** ppChild = pPanel->ppChildren; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bVisible)
                (*ppChild)->Refresh();
        }
    }
}
