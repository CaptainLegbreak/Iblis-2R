unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_1401E43F0(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_1401E43F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_1401E43F0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_1401E43F0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_1401E43F0()
    {
        if (pData)
            reinterpret_cast<Heap_1401E43F0*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_1401E43F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401E43F0* pEvent);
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

struct Unit_1401E43F0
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
static __forceinline bool SetPanel_1401E43F0(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_1401E43F0* pPlayer = reinterpret_cast<Unit_1401E43F0*>(sub_000000014006B290(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_1401E43F0("PanelManager");
        Event_1401E43F0 tEvent(nTarget, nAction);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_1401E43F0*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_1401E43F0* pManager = reinterpret_cast<Manager_1401E43F0*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

struct Widget;
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0
struct Message_1401E43F0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    int* pData;                             // 0x10
};
struct Root_1401E43F0
{
    char unk0x00[0xB8];
    bool bHandled;                          // 0xB8
    bool bB9;                               // 0xB9
    char unk0xBA[0xD0 - 0xBA];
    char* pD0;                              // 0xD0
};
struct Point_1401E43F0 { int nX, nY; };
struct EnumType_0000000140122310;
struct Widget;
struct Widget_1401E43F0
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual bool V08(Point_1401E43F0 tPoint);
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
    Widget_1401E43F0** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
};
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct Flag_1400932B0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400932B0
{
    Node_1400932B0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400932B0* pEntry;                     // 0x10
};

struct Map_1400932B0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400932B0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400932B0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400932B0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400932B0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400932B0
static __declspec(noinline) unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey)
{
    Node_1400932B0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}
void sub_00000001400DCEF0(void* pMap, unsigned long long nKey, bool* pValue);   // 0x00000001400DCEF0
void sub_00000001401E3EB0();   // 0x00000001401E3EB0
struct Object_1401E3F80;
bool sub_00000001401E4890(Object_1401E3F80* pObject);   // 0x00000001401E4890
void sub_00000001401E4120();   // 0x00000001401E4120
int sub_000000014015FE80();   // 0x000000014015FE80
void sub_00000001405FECC0(Widget* pObject);   // 0x00000001405FECC0
void sub_000000014011E210(int* pUnit, int nValue);   // 0x000000014011E210

typedef bool (*Hit_1401E43F0)(Widget_1401E43F0*, Point_1401E43F0);
static __forceinline bool Handle_1401E43F0(Widget_1401E43F0* pThis, const Message_1401E43F0* pEvent)
{
    int* const pData = pEvent->pData;
    switch (pEvent->nAction)
    {
    case 0x4969A1819CF7201Aull:
        if (pData[0] == 0x3B || (pData[0] >= 0x3F && pData[0] <= 0x42))
        {
            if (sub_00000001400932B0(static_cast<const Map_1400932B0*>(g_0000000141E076B0), 0x5C084B9ABBD8DF60ull))
            {
                bool bValue = false;
                sub_00000001400DCEF0(g_0000000141E076B0, 0x5C084B9ABBD8DF60ull, &bValue);
                SetPanel_1401E43F0(0x19, PANEL_CLOSE, true);
            }
        }
        break;
    case 0x1E439768F7DD4594ull:
        if (g_0000000141E076A8 && reinterpret_cast<Root_1401E43F0*>(g_0000000141E076A8)->bHandled)
            break;
        switch (pData[4])
        {
        case 0x17:
            if (sub_000000014015FE80() == 5)
                break;
            SetPanel_1401E43F0(0x19, PANEL_CLOSE, true);
            return true;
        case 5:
            sub_00000001405FECC0(reinterpret_cast<Widget*>(pThis));
            return true;
        case 2:
            sub_00000001401E3EB0();
            if (sub_00000001401E4890(reinterpret_cast<Object_1401E3F80*>(pThis)))
                break;
            sub_00000001401E4120();
            return true;
        }
        break;
    case 0x2D5172CAC7C938Cull:
    {
        const Hit_1401E43F0 pfnHit = (*reinterpret_cast<Hit_1401E43F0* const*>(pThis))[8];
        if (!pfnHit(pThis, Point_1401E43F0{ pData[1], pData[2] }))
            break;
        Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
        if (pUnit)
            sub_000000014011E210(reinterpret_cast<int*>(pUnit), 0x14);
        return true;
    }
    }
    return false;
}

// Handles the chat panel's bindings, keys and clicks.
// 0x00000001401E43F0
void sub_00000001401E43F0(Widget_1401E43F0* pThis, Message_1401E43F0* pEvent)
{
    if (Handle_1401E43F0(pThis, pEvent))
    {
        if (g_0000000141E076A8)
            reinterpret_cast<Root_1401E43F0*>(g_0000000141E076A8)->bHandled = true;
        return;
    }
    sub_00000001405F7FA0(reinterpret_cast<Widget*>(pThis), pEvent);
}
