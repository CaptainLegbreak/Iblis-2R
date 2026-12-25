unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_1401AA310(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_1401AA310
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_1401AA310
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_1401AA310(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_1401AA310()
    {
        if (pData)
            reinterpret_cast<Heap_1401AA310*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_1401AA310
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401AA310* pEvent);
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

struct Unit_1401AA310
{
    int nType;                              // 0x000
    char unk0x004[0x04];
    unsigned int nId;                       // 0x008
    int nMode;                              // 0x00C
    char unk0x010[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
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
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_1401AA310(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = g_0000000141DDF000[nPanel];
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_1401AA310* pPlayer = reinterpret_cast<Unit_1401AA310*>(sub_000000014006B290(g_PlayerIndex));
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
        if (bAlive | !pPlayer)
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
        case 11:
        case 13:
        case 22:
        case 24:
        case 25:
            sub_00000001400800A0(bOpen ? 3 : 0);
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
        const unsigned long long nTarget = HashName_1401AA310("PanelManager");
        Event_1401AA310 tEvent(nTarget, nAction);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_1401AA310*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_1401AA310* pManager = reinterpret_cast<Manager_1401AA310*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
struct IdObjectMap_1400DD120;
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct Unread_1401AB040
{
    unsigned long long n;
};
void sub_00000001401AB040(IdObjectMap_1400DD120& tMap, Unread_1401AB040 tUnread, const void* pSource);   // 0x00000001401AB040
struct Widget;
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0
struct Key_1401AA310
{
    char unk0x00[0x10];
    int nKey;                               // 0x10
};
struct KeyEvent_1401AA310
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    Key_1401AA310* pKey;                           // 0x10
};
struct Root_1401AA310
{
    char unk0x00[0xB8];
    bool bHandled;                          // 0xB8
};

// Handles two keys of the panel: closes panel 15 on one of them.
// 0x00000001401AA310
void sub_00000001401AA310(Widget* pThis, KeyEvent_1401AA310* pEvent)
{
    const unsigned long long nSystem = HashName_1401AA310("SystemMessage");
    const unsigned long long nTarget = pEvent->nTarget;
    if (nTarget == nSystem && pEvent->nAction == HashName_1401AA310("RenderingToHDChanged"))
        sub_00000001401AB040(*(IdObjectMap_1400DD120*)g_0000000141E076B0, Unread_1401AB040(), (const char*)pThis + 0x170);
    else if (nTarget == HashName_1401AA310("InputMessage") && pEvent->nAction == 0x1E439768F7DD4594ull && !(g_0000000141E076A8 && reinterpret_cast<Root_1401AA310*>(g_0000000141E076A8)->bHandled))
    {
        int nKey = pEvent->pKey->nKey;
        bool bHandled = false;
        if (nKey == 5)
            bHandled = true;
        else if (nKey == 0x17 && g_0000000141DEBBA8 != 5)
        {
            SetPanel_1401AA310(15, PANEL_CLOSE, false);
            bHandled = true;
        }
        if (bHandled)
        {
            if (g_0000000141E076A8)
                reinterpret_cast<Root_1401AA310*>(g_0000000141E076A8)->bHandled = true;
            return;
        }
    }
    sub_00000001405F7FA0(pThis, pEvent);
}
