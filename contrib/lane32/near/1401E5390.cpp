unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_1401E5390(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_1401E5390
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18

struct Event_1401E5390
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData;
    bool bEnabled;

    Event_1401E5390(unsigned long long nTargetName, unsigned long long nActionName)
    {
        pData = nullptr;
        bEnabled = true;
        nTarget = nTargetName;
        pData = nullptr;
        bEnabled = true;
        nAction = nActionName;
    }

    ~Event_1401E5390()
    {
        if (pData)
            reinterpret_cast<Heap_1401E5390*>(g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_1401E5390
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401E5390* pEvent);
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

struct Unit_1401E5390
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
inline Event_1401E5390 MakePanelEvent(bool bOpen)
{
    if (bOpen)
        return Event_1401E5390(HashName_1401E5390("PanelManager"), HashName_1401E5390("OpenPanel"));
    return Event_1401E5390(HashName_1401E5390("PanelManager"), HashName_1401E5390("ClosePanel"));
}

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_1401E5390(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = g_0000000141DDF000[nPanel];
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_1401E5390* pPlayer = reinterpret_cast<Unit_1401E5390*>(sub_000000014006B290(g_PlayerIndex));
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
        Event_1401E5390 tEvent = MakePanelEvent(bOpen);
//
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_1401E5390*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_1401E5390* pManager = reinterpret_cast<Manager_1401E5390*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

struct EnumType_0000000140122310;
struct Widget;
struct Widget_1401E5390
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09(bool bValue);
    virtual void V10(bool bValue);
    virtual EnumType_0000000140122310* GetType();   // slot 11
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    char unk0x008[0x50 - 0x08];
    bool b50;                               // 0x050
    bool bVisible;                          // 0x051
    char unk0x052[0x58 - 0x52];
    Widget_1401E5390** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0x170 - 0x68];
    struct Owner_1406172E0* p170;           // 0x170
};
struct Owner_1406172E0
{
    void sub_00000001406172E0(bool bClearCount);   // 0x00000001406172E0
};
extern float g_0000000141DEF328;   // 0x0000000141DEF328
struct Root_1401E5390
{
    char unk0x00[0xB8];
    bool bHandled;                          // 0xB8
    bool bB9;                               // 0xB9
    char unk0xBA[0xD0 - 0xBA];
    char* pD0;                              // 0xD0
};
Widget* sub_0000000140620140(UI* pManager, const char* szName);   // 0x0000000140620140
static __forceinline Widget_1401E5390* GetChildPanel_1401E5390(const char* szName)
{
    return g_0000000141E076A8 ? reinterpret_cast<Widget_1401E5390*>(sub_0000000140620140(g_0000000141E076A8, szName)) : nullptr;
}
static __forceinline void ForChildren_1401E5390(Widget_1401E5390* pWidget)
{
    Widget_1401E5390** ppEnd = pWidget->ppChildren + pWidget->nChildren;
    for (Widget_1401E5390** ppChild = pWidget->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->b50)
            (*ppChild)->V07();
    }
}

static __forceinline bool IsLoading_1401E5390()
{
    if (g_0000000141E076A8)
        return reinterpret_cast<Root_1401E5390*>(g_0000000141E076A8)->bB9;
    return g_0000000141DEF328 > 0.0f;
}

// Closes panel 0x17 and the friends list, then closes the children.
static __forceinline void ClosePanel_1401E5390()
{
    if (GetChildPanel_1401E5390("FriendsListPanel"))
    {
        Event_1401E5390 tEvent = MakePanelEvent(false);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "FriendsListPanel", sizeof("FriendsListPanel"));
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_1401E5390*>(g_0000000141E076A8)->Send(&tEvent);
    }
}
// 0x00000001401E5390
void sub_00000001401E5390(Widget_1401E5390* pThis)
{
    if (IsLoading_1401E5390())
        SetPanel_1401E5390(0x17, PANEL_CLOSE, true);
    if (GetChildPanel_1401E5390("FriendsListPanel"))
    {
        const unsigned long long nAction = HashName_1401E5390("ClosePanel");
        const unsigned long long nTarget = HashName_1401E5390("PanelManager");
        Event_1401E5390 tEvent(nTarget, nAction);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "FriendsListPanel", sizeof("FriendsListPanel"));
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_1401E5390*>(g_0000000141E076A8)->Send(&tEvent);
    }
    pThis->p170->sub_00000001406172E0(true);
    ForChildren_1401E5390(pThis);
}
