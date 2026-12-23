unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_140228350(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140228350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140228350
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_140228350(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140228350()
    {
        if (pData)
            reinterpret_cast<Heap_140228350*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_140228350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140228350* pEvent);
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

struct Unit_140228350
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
static __forceinline bool SetPanel_140228350(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_140228350* pPlayer = reinterpret_cast<Unit_140228350*>(sub_0000000140073B10(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_140228350("PanelManager");
        Event_140228350 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_140228350*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_140228350* pManager = reinterpret_cast<Manager_140228350*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

struct Widget;
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0
struct Message_140228350
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    int* pData;                             // 0x10
};
struct Root_140228350
{
    char unk0x00[0xB8];
    bool bHandled;                          // 0xB8
    bool bB9;                               // 0xB9
    char unk0xBA[0xD0 - 0xBA];
    char* pD0;                              // 0xD0
};
struct Point_140228350 { int nX, nY; };
struct EnumType_000000014014D5A0;
struct Widget;
struct Widget_140228350
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual bool V08(Point_140228350 tPoint);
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
    Widget_140228350** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
};
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
struct Flag_1400A3BB0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400A3BB0
{
    Node_1400A3BB0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400A3BB0* pEntry;                     // 0x10
};

struct Map_1400A3BB0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400A3BB0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400A3BB0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400A3BB0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400A3BB0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400A3BB0
static __declspec(noinline) unsigned char sub_00000001400A3BB0(const Map_1400A3BB0* pMap, unsigned long long nKey)
{
    Node_1400A3BB0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}
void sub_00000001400F8DE0(void* pMap, unsigned long long nKey, bool* pValue);   // 0x00000001400F8DE0
void sub_0000000140227E70();   // 0x0000000140227E70
struct Object_140227F40;
bool sub_00000001402288A0(Object_140227F40* pObject);   // 0x00000001402288A0
void sub_00000001402280E0();   // 0x00000001402280E0
int sub_000000014015FE80();   // 0x000000014015FE80
void sub_000000014066E600(Widget* pObject);   // 0x000000014066E600
void sub_0000000140143630(int* pUnit, int nValue);   // 0x0000000140143630

typedef bool (*Hit_140228350)(Widget_140228350*, Point_140228350);
static __forceinline bool Handle_140228350(Widget_140228350* pThis, const Message_140228350* pEvent)
{
    int* const pData = pEvent->pData;
    switch (pEvent->nAction)
    {
    case 0x4969A1819CF7201Aull:
        if (pData[0] == 0x3B || (pData[0] >= 0x3F && pData[0] <= 0x42))
        {
            if (sub_00000001400A3BB0(static_cast<const Map_1400A3BB0*>(g_0000000141EF6918), 0x5C084B9ABBD8DF60ull))
            {
                bool bValue = false;
                sub_00000001400F8DE0(g_0000000141EF6918, 0x5C084B9ABBD8DF60ull, &bValue);
                SetPanel_140228350(0x19, PANEL_CLOSE, true);
            }
        }
        break;
    case 0x1E439768F7DD4594ull:
        if (g_0000000141EF6910 && reinterpret_cast<Root_140228350*>(g_0000000141EF6910)->bHandled)
            break;
        switch (pData[4])
        {
        case 0x17:
            if (sub_000000014015FE80() == 5)
                break;
            SetPanel_140228350(0x19, PANEL_CLOSE, true);
            return true;
        case 5:
            sub_000000014066E600(reinterpret_cast<Widget*>(pThis));
            return true;
        case 2:
            sub_0000000140227E70();
            if (sub_00000001402288A0(reinterpret_cast<Object_140227F40*>(pThis)))
                break;
            sub_00000001402280E0();
            return true;
        }
        break;
    case 0x2D5172CAC7C938Cull:
    {
        const Hit_140228350 pfnHit = (*reinterpret_cast<Hit_140228350* const*>(pThis))[8];
        if (!pfnHit(pThis, Point_140228350{ pData[1], pData[2] }))
            break;
        Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
        if (pUnit)
            sub_0000000140143630(reinterpret_cast<int*>(pUnit), 0x14);
        return true;
    }
    }
    return false;
}

// Handles the chat panel's bindings, keys and clicks.
// 0x0000000140228350
void sub_0000000140228350(Widget_140228350* pThis, Message_140228350* pEvent)
{
    if (Handle_140228350(pThis, pEvent))
    {
        if (g_0000000141EF6910)
            reinterpret_cast<Root_140228350*>(g_0000000141EF6910)->bHandled = true;
        return;
    }
    sub_00000001406678E0(reinterpret_cast<Widget*>(pThis), pEvent);
}
