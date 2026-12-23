unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_14019CB70(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_14019CB70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_14019CB70
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_14019CB70(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_14019CB70()
    {
        if (pData)
            reinterpret_cast<Heap_14019CB70*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_14019CB70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14019CB70* pEvent);
    char pad008[0xD0 - 0x08];
    void* p0D0;                             // 0x0D0
    char pad0D8;
    bool bD9;                               // 0x0D9
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Unit_14019CB70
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
bool sub_00000001400A0460(int nPanel, int nMode, bool bNotify);   // 0x00000001400A0460
void sub_000000014009FEC0(int nPanel);   // 0x000000014009FEC0
void sub_00000001400A01D0(int nPanel);   // 0x00000001400A01D0
const char* sub_00000001400A0720(int);   // 0x00000001400A0720
void sub_000000014065CCD0(void*, bool);   // 0x000000014065CCD0
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
void sub_00000001400A0CA0(bool bOpen, bool bNotify);   // 0x00000001400A0CA0
void sub_00000001400A0A80(bool bOpen, bool bNotify);   // 0x00000001400A0A80
void sub_000000014008F9E0(int nValue);   // 0x000000014008F9E0
struct Settings_077F30
{
    char pad000[0x5C];
    unsigned char n5C;                      // 0x05C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern bool g_0000000141ECE2D8[32];   // 0x0000000141ECE2D8

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_14019CB70(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_14019CB70* pPlayer = reinterpret_cast<Unit_14019CB70*>(sub_0000000140073B10(g_PlayerIndex));
    const bool bAlive = pPlayer && pPlayer->nType == 0 && !(pPlayer->nFlags & 0x10000) && pPlayer->nMode != 0 && pPlayer->nMode != 0x11;
    switch (nMode)
    {
    case PANEL_OPEN:
        if (bAlive | !pPlayer)
            g_0000000141ECE2D8[nPanel] = true;
        break;
    case PANEL_CLOSE:
        g_0000000141ECE2D8[nPanel] = false;
        break;
    case PANEL_TOGGLE:
        if (bAlive | !pPlayer || nPanel == 5)
            g_0000000141ECE2D8[nPanel] = !bWasOpen;
        break;
    }
    const bool bOpen = sub_00000001400A03E0(nPanel);
    if (!bWasOpen && bOpen)
        sub_000000014009FEC0(nPanel);
    else if (bWasOpen && !bOpen)
        sub_00000001400A01D0(nPanel);
    if (bWasOpen != bOpen && !g_0000000141EBE4B7)
    {
        switch (nPanel)
        {
        case 11:
        case 13:
        case 22:
        case 24:
        case 25:
            sub_000000014008F9E0(bOpen ? 3 : 0);
            break;
        case 1:
        case 4:
            sub_00000001400A0A80(bOpen, bNotify);
            break;
        case 2:
        case 14:
        case 15:
        case 19:
        case 21:
        case 30:
            sub_00000001400A0CA0(bOpen, bNotify);
            break;
        }
    }
    const char* szName = sub_00000001400A0720(nPanel);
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
        const unsigned long long nAction = sub_00000001400649B0(szAction + 1, nHash);
        const unsigned long long nTarget = HashName_14019CB70("PanelManager");
        Event_14019CB70 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_14019CB70*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_14019CB70* pManager = reinterpret_cast<Manager_14019CB70*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct StringView_1401EB9D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

inline unsigned long long Length_14019CB70(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

__forceinline const char* GetText_14019CB70(StringView_1401EB9D0 tName)
{
    return (const char*)sub_00000001404C3C50(&tName);
}
struct WidgetType
{
    char aUnknown00[0x10];
    WidgetType* parent;       // 0x10
};
typedef WidgetType EnumType_000000014014D5A0;
struct Widget;
struct Widget_14019CB70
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
    virtual EnumType_000000014014D5A0* GetType();   // slot 11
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
    Widget_14019CB70** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0x57A - 0x68];
    bool b57A;                              // 0x57A
};
struct Widget;
struct Screen_14019CB70
{
    char unk0x00[0x440];
    Widget* pPrompts;                       // 0x440
};
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_0000000140670C80(Widget* pWidget, int nIndex, const String_140035890& tText);   // 0x0000000140670C80
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs its callers here use the type it returns
struct Focus_14019CB70
{
    char unk0x000[0x188];
    Widget_14019CB70* pActive;                     // 0x188
    Widget_14019CB70* pRelated;                    // 0x190
};
struct Root_14019CB70
{
    char unk0x00[0xB8];
    bool bHandled;                          // 0xB8
    bool bB9;                               // 0xB9
    char unk0xBA[0xD0 - 0xBA];
    Focus_14019CB70* pFocus;                              // 0xD0
};
static __forceinline bool IsA_14019CB70(Widget_14019CB70* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}
static __forceinline Widget_14019CB70* AsButton_14019CB70(Widget_14019CB70* pWidget)
{
    if (pWidget && IsA_14019CB70(pWidget, sub_000000014066C0A0()))
        return pWidget;
    return nullptr;
}
static __forceinline void ForChildren_14019CB70(Widget_14019CB70* pWidget)
{
    Widget_14019CB70** ppEnd = pWidget->ppChildren + pWidget->nChildren;
    for (Widget_14019CB70** ppChild = pWidget->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->b50)
            (*ppChild)->V02();
    }
}

// Closes the waypoint panel once the local player is dead, and keeps the controller's travel prompt.
// 0x000000014019CB70
void sub_000000014019CB70(Widget_14019CB70* pThis)
{
    Unit_14019CB70* pUnit = reinterpret_cast<Unit_14019CB70*>(sub_0000000140073B10(g_PlayerIndex));
    if (!pUnit || pUnit->nMode == 0x11)
        SetPanel_14019CB70(0x13, PANEL_CLOSE, false);
    if (g_0000000141EBE4B7)
    {
        Screen_14019CB70* pScreen = reinterpret_cast<Screen_14019CB70*>(sub_000000014018B0C0());
        if (pScreen && pScreen->pPrompts)
        {
            Widget* pPrompts = pScreen->pPrompts;
            Widget_14019CB70* pButton = AsButton_14019CB70(reinterpret_cast<Root_14019CB70*>(g_0000000141EF6910)->pFocus->pRelated);
            if (reinterpret_cast<Root_14019CB70*>(g_0000000141EF6910)->pFocus->pActive == pThis && pButton && !pButton->b57A)
            {
                const char* pszText = GetText_14019CB70({ "ControllerPromptTravelToWaypoint", 0x20 });
                String_140035890 tText;
                sub_000000014005CDA0(&tText, pszText, Length_14019CB70(pszText));
                sub_0000000140670C80(pPrompts, 0, tText);
            }
            else
                sub_0000000140670F90((Handler_140670F90*)pPrompts, 0);
        }
    }
    if (pThis->b50)
        ForChildren_14019CB70(pThis);
}
