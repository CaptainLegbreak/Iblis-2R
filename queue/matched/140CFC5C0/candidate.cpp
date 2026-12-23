using U64 = unsigned long long;
U64 sub_00000001400649B0(const char*, U64);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*, const void*, U64);   // 0x00000001406577E0

struct UI;
struct UIVtbl_140CFC5C0
{
    void* apSlots[4];
    void (*pfnDispatch)(UI* pUI, void* pMessage);
};
struct UI
{
    UIVtbl_140CFC5C0* pVtbl;
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Heap_140CFC5C0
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
struct Message_140CFC5C0
{
    U64 nTarget;            // 0x00
    U64 nAction;            // 0x08
    void* pData;            // 0x10
    bool bOwned;            // 0x18

    Message_140CFC5C0(const char* szTarget, U64 nTargetSeed, const char* szAction, U64 nActionSeed)
    {
        const U64 nActionValue = sub_00000001400649B0(szAction, nActionSeed);
        const U64 nTargetValue = sub_00000001400649B0(szTarget, nTargetSeed);
        pData = nullptr;
        bOwned = true;
        nTarget = nTargetValue;
        nAction = nActionValue;
    }
    ~Message_140CFC5C0()
    {
        if (pData)
            reinterpret_cast<Heap_140CFC5C0*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

struct Child_140CFC5C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Update();      // 0x38

    char a08[0x48];
    bool bVisible;              // 0x50
};

struct Panel_140CFC5C0
{
    char a00[0x50];
    char a50[8];
    Child_140CFC5C0** ppChildren;       // 0x58
    unsigned long long nChildren;       // 0x60
};

struct Panel;
struct Widget;
struct Hud_140CFC5C0
{
    char unk0x000[0x440];
    Widget* pWidget;                    // 0x440
};
Panel* sub_000000014018B0C0();   // 0x000000014018B0C0
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90

// With a controller in use, clears two states of the hud's widget and asks the panel manager to close the controller
// overlay; then updates every visible child of this panel.
// 0x0000000140CFC5C0
void sub_0000000140CFC5C0(Panel_140CFC5C0* pPanel)
{
    if (g_0000000141EBE4B7)
    {
        if (Panel* pHud = sub_000000014018B0C0())
        {
            if (Widget* pWidget = reinterpret_cast<Hud_140CFC5C0*>(pHud)->pWidget)
            {
                sub_0000000140670F90((Handler_140670F90*)pWidget, 0);
                sub_0000000140670F90((Handler_140670F90*)pWidget, 2);
            }
        }
        Message_140CFC5C0 tMessage("anelManager", 0xAF640D4C86023FCFull, "losePanel", 0xAF63FE4C86022652ull);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tMessage), "ControllerOverlay", 0x12);
        tMessage.bOwned = true;
        UI* pUI = g_0000000141EF6910;
        if (pUI)
            pUI->pVtbl->pfnDispatch(pUI, &tMessage);
    }
    Child_140CFC5C0** ppEnd = pPanel->ppChildren + pPanel->nChildren;
    for (Child_140CFC5C0** ppChild = pPanel->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bVisible)
            (*ppChild)->Update();
    }
}
