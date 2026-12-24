using U64 = unsigned long long;
U64 sub_000000014005FAB0(const char*, U64);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*, const void*, U64);   // 0x00000001405E7EA0

struct UI;
struct UIVtbl_140C84170
{
    void* apSlots[4];
    void (*pfnDispatch)(UI* pUI, void* pMessage);
};
struct UI
{
    UIVtbl_140C84170* pVtbl;
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Heap_140C84170
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// A UI message: target and action names (hashed), and a payload it owns.
struct Message_140C84170
{
    U64 nTarget;            // 0x00
    U64 nAction;            // 0x08
    void* pData;            // 0x10
    bool bOwned;            // 0x18

    Message_140C84170(const char* szTarget, U64 nTargetSeed, const char* szAction, U64 nActionSeed)
    {
        const U64 nActionValue = sub_000000014005FAB0(szAction, nActionSeed);
        const U64 nTargetValue = sub_000000014005FAB0(szTarget, nTargetSeed);
        pData = nullptr;
        bOwned = true;
        nTarget = nTargetValue;
        nAction = nActionValue;
    }
    ~Message_140C84170()
    {
        if (pData)
            reinterpret_cast<Heap_140C84170*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

struct Child_140C84170
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Refresh();     // 0x10

    char a08[0x48];
    bool bVisible;              // 0x50
};

struct Panel_140C84170
{
    char a00[0x50];
    bool bVisible;                      // 0x50
    char a51[7];
    Child_140C84170** ppChildren;       // 0x58
    unsigned long long nChildren;       // 0x60
};

// Asks the panel manager to close the controller-reconnect panel (unless a controller is in use), then refreshes
// every visible child of this panel when it is visible.
// 0x0000000140C84170
void sub_0000000140C84170(Panel_140C84170* pPanel)
{
    if (!g_0000000141DCF25F)
    {
        Message_140C84170 tMessage("anelManager", 0xAF640D4C86023FCFull, "losePanel", 0xAF63FE4C86022652ull);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessage), "ControllerReconnectPanel", 0x19);
        tMessage.bOwned = true;
        UI* pUI = g_0000000141E076A8;
        if (pUI)
            pUI->pVtbl->pfnDispatch(pUI, &tMessage);
    }
    if (pPanel->bVisible)
    {
        Child_140C84170** ppEnd = pPanel->ppChildren + pPanel->nChildren;
        for (Child_140C84170** ppChild = pPanel->ppChildren; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bVisible)
                (*ppChild)->Refresh();
        }
    }
}
