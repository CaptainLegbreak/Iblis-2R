unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_1401E5610(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_1401E5610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18

struct Event_1401E5610
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_1401E5610(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_1401E5610()
    {
        if (pData)
            reinterpret_cast<Heap_1401E5610*>(g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_1401E5610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401E5610* pEvent);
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

struct Unit_1401E5610
{
    int nType;                              // 0x000
    char unk0x004[0x04];
    unsigned int nId;                       // 0x008
    int nMode;                              // 0x00C
    char unk0x010[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
    unsigned int nFlags2;                   // 0x128
};

bool sub_00000001400A03E0(int nPanel);   // 0x00000001400A03E0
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

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_1401E5610(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_1401E5610* pPlayer = reinterpret_cast<Unit_1401E5610*>(sub_000000014006B290(g_PlayerIndex));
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
    const bool bOpen = sub_00000001400A03E0(nPanel);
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
        const char* szAction;
        unsigned long long nHash;
        if (bOpen)
        {
            nHash = 0xaf64024c86022d1eull;
            szAction = "OpenPanel";
        }
        else
        {
            nHash = 0xaf63fe4c86022652ull;
            szAction = "ClosePanel";
        }
        const unsigned long long nAction = sub_000000014005FAB0(szAction + 1, nHash);
        const unsigned long long nTarget = HashName_1401E5610("PanelManager");
        Event_1401E5610 tEvent(nTarget, nAction);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_1401E5610*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_1401E5610* pManager = reinterpret_cast<Manager_1401E5610*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

struct Widget_1401E5610
{
    virtual void V00();
    virtual void V01();
    virtual void Update();                  // slot 2
    char unk0x008[0x50 - 0x08];
    bool b50;                               // 0x050
    bool bVisible;                          // 0x051
    char unk0x052[0x58 - 0x52];
    Widget_1401E5610** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0x170 - 0x68];
    char* p170;                             // 0x170
};
struct Widget;
Widget* sub_0000000140620140(UI* pManager, const char* szName);   // 0x0000000140620140
extern bool g_0000000141C79061;   // 0x0000000141C79061

static __forceinline Widget_1401E5610* GetChildPanel_1401E5610(const char* szName)
{
    return g_0000000141E076A8 ? reinterpret_cast<Widget_1401E5610*>(sub_0000000140620140(g_0000000141E076A8, szName)) : nullptr;
}

static __forceinline void UpdateChildren_1401E5610(Widget_1401E5610* pWidget)
{
    if (!pWidget->b50)
        return;
    Widget_1401E5610** ppEnd = pWidget->ppChildren + pWidget->nChildren;
    for (Widget_1401E5610** ppChild = pWidget->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->b50)
            (*ppChild)->Update();
    }
}

__forceinline void Show(char* pList, char c, char cLocked) { pList[0x588] = c; if (!cLocked) pList[0x459] = 0; }
// Closes panel 5 when it is locked, and keeps the panel's list behind the friends and bug panels.
// 0x00000001401E5610
void sub_00000001401E5610(Widget_1401E5610* pThis)
{
    if (g_0000000141C79061)
        SetPanel_1401E5610(5, PANEL_CLOSE, true);
    Widget_1401E5610* pFriends = GetChildPanel_1401E5610("FriendsListPanel");
    Widget_1401E5610* pBug = GetChildPanel_1401E5610("BugPanel");
    const bool bFriends = pFriends && pFriends->bVisible;
    const bool bBug = pBug && pBug->bVisible;
    char* pList = pThis->p170;
    if (bFriends || bBug)
        pList[0x588] = 0;
    else if (g_0000000141DCF25F)
        pList[0x588] = 1;
    else
    {
        pList[0x588] = 1;
        pList[0x459] = 0;
    }
    UpdateChildren_1401E5610(pThis);
}
