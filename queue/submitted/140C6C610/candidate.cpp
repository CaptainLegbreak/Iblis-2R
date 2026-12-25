unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_140C6C610(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140C6C610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C6C610
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData;
    bool bEnabled;

    Event_140C6C610(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
        bEnabled = true;
        pData = nullptr;
    }

    ~Event_140C6C610()
    {
        if (pData)
            reinterpret_cast<Heap_140C6C610*>(&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_140C6C610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C6C610* pEvent);
    char pad008[0xD0 - 0x08];
    void* p0D0;                             // 0x0D0
    char pad0D8;
    bool bD9;                               // 0x0D9
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Unit_140C6C610
{
    int nType;                              // 0x000
    char unk0x004[0x04];
    unsigned int nId;                       // 0x008
    int nMode;                              // 0x00C
    char unk0x010[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
    unsigned int nFlags2;                   // 0x128
};

bool sub_000000014008FC90(int nPanel, int nMode, bool bNotify);   // 0x000000014008FC90
void sub_000000014008F820(int nPanel);   // 0x000000014008F820
void sub_000000014008FB30(int nPanel);   // 0x000000014008FB30
const char* sub_000000014008FF60(int);   // 0x000000014008FF60
void sub_00000001405ED370(void*, bool);   // 0x00000001405ED370
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_0000000140090600(bool bOpen, bool bNotify);   // 0x0000000140090600
void sub_0000000140090420(bool bOpen, bool bNotify);   // 0x0000000140090420
void sub_00000001400800A0(int nValue);   // 0x00000001400800A0
struct Settings_077F30
{
    char pad000[0x5C];
    unsigned char n5C;                      // 0x05C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern bool g_0000000141DDF000[32];   // 0x0000000141DDF000

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// The event that says that a panel opened or closed, made whole in each arm.
inline Event_140C6C610 MakePanelEvent(bool bOpen)
{
    if (bOpen)
        return Event_140C6C610(HashName_140C6C610("PanelManager"), HashName_140C6C610("OpenPanel"));
    return Event_140C6C610(HashName_140C6C610("PanelManager"), HashName_140C6C610("ClosePanel"));
}

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_140C6C610(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = g_0000000141DDF000[nPanel];
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_140C6C610* pPlayer = reinterpret_cast<Unit_140C6C610*>(sub_000000014006B290(g_PlayerIndex));
    const bool bAlive = pPlayer && pPlayer->nType == 0 && !(pPlayer->nFlags & 0x10000) && pPlayer->nMode != 0 && pPlayer->nMode != 0x11;
    switch (nMode)
    {
    case PANEL_OPEN:
        if (bAlive | !pPlayer)
            g_0000000141DDF000[nPanel] = true;
        break;
    case PANEL_CLOSE:
        g_0000000141DDF000[nPanel] = false;
        break;
    case PANEL_TOGGLE:
        if (bAlive | !pPlayer || nPanel == 5)
            g_0000000141DDF000[nPanel] = !bWasOpen;
        break;
    }
    const bool bOpen = g_0000000141DDF000[nPanel];
    if (!bWasOpen && bOpen)
        sub_000000014008F820(nPanel);
    else if (bWasOpen && !bOpen)
        sub_000000014008FB30(nPanel);
    if (bWasOpen != bOpen && !g_0000000141DCF25F)
    {
        switch (nPanel)
        {
        case 11:
        case 13:
        case 22:
        case 24:
        case 25:
            sub_00000001400800A0(bOpen ? 3 : 0);
            break;
        case 1:
        case 4:
            sub_0000000140090420(bOpen, bNotify);
            break;
        case 2:
        case 14:
        case 15:
        case 19:
        case 21:
        case 30:
            sub_0000000140090600(bOpen, bNotify);
            break;
        }
    }
    const char* szName = sub_000000014008FF60(nPanel);
    if (szName)
    {
        Event_140C6C610 tEvent = MakePanelEvent(bOpen);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_140C6C610*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_140C6C610* pManager = reinterpret_cast<Manager_140C6C610*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

struct Widget;
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0
struct D2UnitStrc;
D2UnitStrc* sub_0000000140C6D100();   // 0x0000000140C6D100
void sub_0000000140C81E10(void* pUnit);   // 0x0000000140C81E10
struct Point_140C6C610 { int nX, nY; };
void sub_0000000140C6F870(Widget* pThis, Point_140C6C610 tPoint);   // 0x0000000140C6F870
void sub_00000001405FECC0(Widget* pObject);   // 0x00000001405FECC0
struct Root_140C6C610
{
    char unk0x00[0xB8];
    bool bHandled;                          // 0xB8
    bool bB9;                               // 0xB9
    char unk0xBA[0xD0 - 0xBA];
    char* pD0;                              // 0xD0
};
struct Data_140C6C610
{
    int n00;                                // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    int n0C;                                // 0x0C
    int nAction;                            // 0x10
};
struct Event2_140C6C610
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    Data_140C6C610* pData;                         // 0x10
};

// Handles the hireling panel's buttons, the mouse and the controller.
// 0x0000000140C6C610
void sub_0000000140C6C610(Widget* pThis, Event2_140C6C610* pEvent)
{
    bool bHandled = false;
    switch (pEvent->nTarget)
    {
    case 0x652FAC79878E85D8ull:
    {
        switch (pEvent->nAction)
        {
        case 0x97C0052892BFCBC6ull:
            sub_0000000140C81E10(sub_0000000140C6D100());
            break;
        case 0x5E8250FB85D64C23ull:
            SetPanel_140C6C610(0x1E, PANEL_TOGGLE, false);
            bHandled = true;
            break;
        }
    }
    break;
    case 0x4AE067C6248B6042ull:
    {
        Data_140C6C610* pData = pEvent->pData;
        const unsigned long long nMove = HashName_140C6C610("MouseMove");
        const unsigned long long nAction = pEvent->nAction;
        if (nAction == nMove)
        {
            Point_140C6C610 tPoint = { pData->nX, pData->nY };
            sub_0000000140C6F870(pThis, tPoint);
        }
        else if (nAction == HashName_140C6C610("ControllerActionBegin")
            && !(g_0000000141E076A8 && reinterpret_cast<Root_140C6C610*>(g_0000000141E076A8)->bHandled))
        {
            switch (pData->nAction)
            {
            case 5:
                sub_00000001405FECC0(pThis);
                bHandled = true;
                break;
            case 10:
                sub_0000000140C81E10(sub_0000000140C6D100());
                bHandled = true;
                break;
            }
        }
    }
    break;
    }
    if (bHandled)
    {
        if (g_0000000141E076A8)
            reinterpret_cast<Root_140C6C610*>(g_0000000141E076A8)->bHandled = true;
        return;
    }
    sub_00000001405F7FA0(pThis, pEvent);
}
