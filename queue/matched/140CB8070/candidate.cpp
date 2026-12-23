#include <new>
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_140CB8070(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140CB8070
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140CB8070
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_140CB8070(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140CB8070()
    {
        if (pData)
            reinterpret_cast<Heap_140CB8070*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_140CB8070
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CB8070* pEvent);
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

struct Unit_140CB8070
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
static __forceinline bool SetPanel_140CB8070(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_140CB8070* pPlayer = reinterpret_cast<Unit_140CB8070*>(sub_0000000140073B10(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_140CB8070("PanelManager");
        Event_140CB8070 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_140CB8070*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_140CB8070* pManager = reinterpret_cast<Manager_140CB8070*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Widget;
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0
struct Message_140CB8070
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    int* pData;                             // 0x10
};
struct EnumType_000000014014D5A0
{
    char aUnknown000[0x10];
    EnumType_000000014014D5A0* pBase;       // 0x10
};
struct Widget;
struct Widget_140CB8070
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
    Widget_140CB8070** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0x168 - 0x68];
    int nAct;                               // 0x168
    char unk0x16C[0xAB0 - 0x16C];
    bool bAB0;                              // 0xAB0
};
Widget* sub_000000014068FC60(UI* pManager, const char* szName);   // 0x000000014068FC60
static __forceinline Widget_140CB8070* GetChildPanel_140CB8070(const char* szName)
{
    return g_0000000141EF6910 ? reinterpret_cast<Widget_140CB8070*>(sub_000000014068FC60(g_0000000141EF6910, szName)) : nullptr;
}
static __forceinline bool IsA_140CB8070(Widget_140CB8070* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}
static __forceinline void SendPanel_140CB8070(const char* szAction, const char* szPanel, unsigned long long nSize)
{
    const unsigned long long nAction = HashName_140CB8070(szAction);
    const unsigned long long nTarget = HashName_140CB8070("PanelManager");
    Event_140CB8070 tEvent(nTarget, nAction);
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szPanel, nSize);
    tEvent.bEnabled = true;
    if (g_0000000141EF6910)
        reinterpret_cast<Manager_140CB8070*>(g_0000000141EF6910)->Send(&tEvent);
}
struct QuestEntry_140CB8070
{
    unsigned short nSpeech;                 // 0x00
    char unk0x02;
    unsigned char nQuest;                   // 0x03
    char unk0x04[0x0A - 0x04];
    char aActive[4];                        // 0x0A
    char unk0x0E[0x13C - 0x0E];
};
struct Quest_140CB8070
{
    char n00;                               // 0x00
    char nIndex;                            // 0x01
    char n02;                               // 0x02
    unsigned char nAct;                     // 0x03
    char unk0x04[0x14 - 0x04];
    int nId;                                // 0x14
};
extern const Quest_140CB8070 g_0000000141621E30[0x29];   // 0x0000000141621E30
struct Manager_0000000140CB7440;
void sub_0000000140CB7520(Manager_0000000140CB7440* pManager, int nValue);   // 0x0000000140CB7520
struct D2Object140D33A80Strc;
void sub_0000000140CB8620(D2Object140D33A80Strc* pPanel);   // 0x0000000140CB8620
Widget* sub_0000000140CB6DF0(Widget* pRoot, int nQuest);   // 0x0000000140CB6DF0
// An optional value: raw storage for the value, then the engaged flag. The value is constructed in place, so assigning a
// plain value goes through a temporary whose slot stays reserved in the frame.
struct OptionalInt_140CB8070
{
    alignas(int) char aValue[sizeof(int)];     // 0x00
    bool bHasValue;                            // 0x04

    int& Get() { return *reinterpret_cast<int*>(aValue); }
    const int& Get() const { return *reinterpret_cast<const int*>(aValue); }

    OptionalInt_140CB8070(int nValue)
    {
        new (&Get()) int(nValue);
        bHasValue = true;
    }

    OptionalInt_140CB8070& operator=(const OptionalInt_140CB8070& tOther)
    {
        if (tOther.bHasValue)
        {
            if (bHasValue)
                Get() = tOther.Get();
            else
            {
                new (&Get()) int(tOther.Get());
                bHasValue = true;
            }
        }
        else
            bHasValue = false;
        return *this;
    }
};
extern OptionalInt_140CB8070 g_0000000141EAAFF8;   // 0x0000000141EAAFF8
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
EnumType_000000014014D5A0* sub_0000000140675C90();   // 0x0000000140675C90

static __forceinline const Quest_140CB8070* GetQuest_140CB8070(int nId)
{
    if (nId < 0x29 && g_0000000141621E30[nId].nId == nId)
        return &g_0000000141621E30[nId];
    return nullptr;
}
static __forceinline bool IsSpeechOpen_140CB8070()
{
    Widget_140CB8070* pSpeech = GetChildPanel_140CB8070("QuestLogSpeechPanel");
    return pSpeech && pSpeech->bVisible;
}

// Handles the quest log's messages: a quest's own news, its tabs, and the close and speech buttons.
// 0x0000000140CB8070
void sub_0000000140CB8070(Widget_140CB8070* pThis, Message_140CB8070* pEvent)
{
    if (pEvent->nTarget == HashName_140CB8070("QuestLogPanelMessage"))
    {
        switch (pEvent->nAction)
        {
        case 0xF8CF9661C23D4267ull:
        {
            const Quest_140CB8070* pQuest = GetQuest_140CB8070(*pEvent->pData);
            if (IsSpeechOpen_140CB8070())
                break;
            if (pQuest && pQuest->nAct == pThis->nAct)
            {
                const unsigned long long nAction = HashName_140CB8070("SelectQuest");
                const unsigned long long nTarget = HashName_140CB8070("QuestLogPanelMessage");
                Event_140CB8070 tEvent(nTarget, nAction);
                tEvent.bEnabled = false;
                sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), &pQuest->nIndex, 1);
                if (g_0000000141EF6910)
                    reinterpret_cast<Manager_140CB8070*>(g_0000000141EF6910)->Send(&tEvent);
            }
            break;
        }
        case 0xCEB2CC255C18D304ull:
            sub_0000000140CB7520(reinterpret_cast<Manager_0000000140CB7440*>(pThis), *pEvent->pData);
            break;
        case 0xC7AA6F2D755A350Dull:
            sub_0000000140CB8620(reinterpret_cast<D2Object140D33A80Strc*>(pThis));
            break;
        case 0x6C783B699E2539D1ull:
        {
            if (IsSpeechOpen_140CB8070())
                break;
            QuestEntry_140CB8070* pEntries = reinterpret_cast<QuestEntry_140CB8070*>(reinterpret_cast<char*>(pThis) + 0x39E);
            for (int i = 0; i < 6; ++i)
            {
                QuestEntry_140CB8070& tEntry = pEntries[i];
                if (*reinterpret_cast<int*>(tEntry.aActive) == 0)
                    continue;
                Widget_140CB8070* pButton = reinterpret_cast<Widget_140CB8070*>(sub_0000000140CB6DF0(reinterpret_cast<Widget*>(pThis), tEntry.nQuest));
                if (!pButton || !pButton->bAB0)
                    continue;
                const unsigned short nSpeech = tEntry.nSpeech;
                if (nSpeech == 0xE8C || nSpeech == 0xE8D)
                    continue;
                g_0000000141EAAFF8 = nSpeech;
                SendPanel_140CB8070("OpenPanel", "QuestLogSpeechPanel", sizeof("QuestLogSpeechPanel"));
                Widget_140CB8070* pText = reinterpret_cast<Widget_140CB8070*>(((void*)UI_FindDescendantByName((Object_0000000140667550*)(reinterpret_cast<D2Object140D33A80Strc*>(pThis)), "LongDescription")));
                if (pText && IsA_140CB8070(pText, sub_0000000140675C90()))
                {
                    pText->V09(false);
                    pText->V10(false);
                }
                break;
            }
            break;
        }
        case 0x5E8250FB85D64C23ull:
            SetPanel_140CB8070(14, PANEL_CLOSE, true);
            break;
        }
    }
    sub_00000001406678E0(reinterpret_cast<Widget*>(pThis), pEvent);
}
