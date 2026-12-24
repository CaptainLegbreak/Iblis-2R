// The context menu panel closes: stops its owner's animation, closes the menu, hides its rows, unloads the panel and
// forgets the menu.
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Message_140CAB200
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18

    Message_140CAB200(unsigned long long nNewTarget, unsigned long long nNewEvent) : pData(nullptr), bOwned(true)
    {
        nTarget = nNewTarget;
        nEvent = nNewEvent;
    }
    void SetText(const char* szText)
    {
        if (szText)
        {
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(this), szText, strlen(szText) + 1);
            bOwned = true;
        }
    }
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message_140CAB200* pMessage);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    bool bText;                             // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Hide();                    // +0x38

    const char* name;                       // 0x08
    char pad10[0x50 - 0x10];
    bool active;                            // 0x50
    char pad51[0x58 - 0x51];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
struct Hud_140CAB200 : Widget
{
    char pad68[0x440 - 0x68];
    Handler_140670F90* pHandler;            // 0x440
};
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
struct Menu_14008D2C0
{
    void Reset();   // 0x000000014008D2C0
};
struct Panel_140CAB200 : Widget
{
    char pad68[0x2B0 - 0x68];
    Menu_14008D2C0 tMenu;                   // 0x2B0
};
inline UI* Finish_140CAB200(Message_140CAB200& tMessage, UI* pUI)
{
    if (pUI)
    {
        pUI->Send(&tMessage);
        pUI = g_0000000141EF6910;
    }
    if (tMessage.pData)
    {
        (&g_0000000141A87F18)->Free(tMessage.pData);
        pUI = g_0000000141EF6910;
    }
    return pUI;
}

// 0x0000000140CAB200
void sub_0000000140CAB200(Panel_140CAB200* pPanel)
{
    if (g_0000000141EBE4B7)
    {
        if (Hud_140CAB200* pHud = static_cast<Hud_140CAB200*>(sub_000000014018B0C0()))
        {
            if (Handler_140670F90* pHandler = pHud->pHandler)
            {
                sub_0000000140670F90(pHandler, 1);
                sub_0000000140670F90(pHandler, 10);
            }
        }
    }
    {
    const unsigned long long nClose = sub_00000001400649B0("losePanel", 0xAF63FE4C86022652ull);
    Message_140CAB200 tClose(sub_00000001400649B0("anelManager", 0xAF640D4C86023FCFull), nClose);
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tClose), "ContextMenu", 12);
    tClose.bOwned = true;
    UI* pUI = Finish_140CAB200(tClose, g_0000000141EF6910);
    Widget** pp = pPanel->begin();
    Widget** ppEnd = pPanel->end();
    if (pp != ppEnd)
    {
        do
        {
            if ((*pp)->active)
                (*pp)->Hide();
        } while (++pp != ppEnd);
        pUI = g_0000000141EF6910;
    }
    const unsigned long long nUnload = sub_00000001400649B0("nloadPanel", 0xAF64084C86023750ull);
    Message_140CAB200 tUnload(sub_00000001400649B0("anelManager", 0xAF640D4C86023FCFull), nUnload);
    void* pData = nullptr;
    if (const char* szName = pPanel->name)
    {
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tUnload), szName, strlen(szName) + 1);
        pData = tUnload.pData;
        pUI = g_0000000141EF6910;
        tUnload.bOwned = true;
    }
    if (pUI)
    {
        pUI->Send(&tUnload);
        pData = tUnload.pData;
    }
    if (pData)
        (&g_0000000141A87F18)->Free(pData);
    }
    pPanel->tMenu.Reset();
}
