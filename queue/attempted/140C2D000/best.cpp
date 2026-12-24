#include <algorithm>
#include <cstring>

struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct IAllocator_1405E7EA0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Event_140C2D000
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18
};
struct InputData_140C2D000
{
    char unk0x00[0x10];
    int nCommand;                           // 0x10
};

struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
};
struct Point_140C2D000
{
    int x;
    int y;
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetHighlighted(void* pItem);   // +0x48
    virtual void SetSelected(void* pItem);      // +0x50
    virtual WidgetType* GetType();              // +0x58
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void MoveFocus(Point_140C2D000 tPosition);   // +0x98
    char unk0x08[0x28];
    Widget* pParent;                        // 0x030
    char unk0x38[0x18];
    bool bVisible;                          // 0x050
    char unk0x51[0x4F3];
    Point_140C2D000 tPosition;              // 0x544
};
struct EntryArray_140C2D000
{
    void** ppEntries;                       // 0x00
    unsigned long long nEntries;            // 0x08
};
// A list of the chronicle: the entry it stands on and the one it goes back to.
struct EntryList : Widget
{
};
struct EntryListView
{
    char unk0x000[0xE8];
    Widget* pSelector;                      // 0x0E8
    char unk0x0F0[0x28];
    int nSaved;                             // 0x118
    bool bSaved;                            // 0x11C
    char unk0x11D[0xE3];
    int nCurrent;                           // 0x200
    char unk0x204[4];
    EntryArray_140C2D000* pEntries;         // 0x208
};
struct FocusOwnerView
{
    char unk0x000[0x5A0];
    Widget* pList;                          // 0x5A0
};
struct RewardsView
{
    char unk0x000[0x160];
    Widget* pFocus;                         // 0x160
};
struct PanelGroup
{
    char unk0x000[0x190];
    Widget* pFocused;                       // 0x190
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C2D000* pMessage);
    char unk0x08[0xB0];
    bool bInputHandled;                     // 0x0B8
    char unk0x0B9[0x17];
    PanelGroup* group;                      // 0x0D0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI*, const char*);   // 0x0000000140620140
WidgetType* sub_0000000140643200();   // 0x0000000140643200
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140C8CD00();   // 0x0000000140C8CD00
EnumType_0000000140122310* sub_00000001406034D0();   // 0x00000001406034D0
struct Node_140C2E690;
Node_140C2E690* sub_0000000140C2E690(Node_140C2E690* pNode);   // 0x0000000140C2E690
void sub_00000001406420D0(void* pOwner, int nIndex, void* pArg1, void* pArg2);   // 0x00000001406420D0

struct Handler_1406013D0;
struct StringView_1406013D0;
void sub_00000001406013D0(Handler_1406013D0* pThis, int nValue, const StringView_1406013D0* pName);   // 0x00000001406013D0
struct Overlay_140156960
{
    char unk0x000[0x440];
    Handler_1406013D0* pPages;              // 0x440
};
struct Panel;
Panel* sub_0000000140156960();   // 0x0000000140156960

struct StringView_1401A9400
{
    const char* pData;
    unsigned long long nSize;
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_14007A040() {}
    void Set(const char* szText) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), szText, *szText ? strlen(szText) : 0); }
    void Free()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct String_CA9EE0
{
    char* data;
    unsigned long long size, capacity;
    char storage[50];

    void Free()
    {
        if (!(capacity & 0x8000000000000000ull))
        {
            char* pOld = data;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Owner_CA9EE0;
String_CA9EE0* sub_0000000140C2E360(Owner_CA9EE0* owner, String_CA9EE0* result, int index);   // 0x0000000140C2E360

struct Screen_140C2DC80;
void sub_0000000140C2DC80(Screen_140C2DC80* pScreen);   // 0x0000000140C2DC80
struct ChroniclePanel
{
    char unk0x000[0x1A8];
    int nPage;                              // 0x1A8
};
bool sub_0000000140C8D5F0(ChroniclePanel* pThis, Event_140C2D000* pEvent);   // 0x0000000140C8D5F0

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}
__forceinline void Send(Event_140C2D000* pMessage)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator_1405E7EA0*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}
__forceinline bool IsKind(WidgetType* pType, WidgetType* pWanted)
{
    for (; pType; pType = pType->pParent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}
template<class T> __forceinline bool IsKind(Widget* pWidget, T* (*pfnType)())
{
    WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->pParent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}
template<class T> __forceinline Widget* Cast(Widget* pWidget, T* (*pfnType)())
{
    if (!pWidget)
        return nullptr;
    WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
    return IsKind(pWidget->GetType(), pWanted) ? pWidget : nullptr;
}
__forceinline Widget* FindOpenPanel(const char* szName)
{
    return g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, szName) : nullptr;
}
__forceinline bool IsRewardsOpen()
{
    Widget* pPanel = FindOpenPanel("ChronicleRewardsPanel");
    return pPanel && pPanel->bVisible;
}
__forceinline void SetPrompt(Handler_1406013D0* pPages, const char* szText, String_14007A040& sText)
{
    if (pPages)
    {
        sText.Set(szText);
        sub_00000001406013D0(pPages, 0x17, reinterpret_cast<const StringView_1406013D0*>(&sText));
        sText.Free();
    }
}
static __forceinline const int& Smaller(const int& nFirst, const int& nSecond)
{
    return nSecond < nFirst ? nSecond : nFirst;
}
__forceinline int CurrentEntry(EntryListView* pList, int& nLast)
{
    if (pList->pEntries && pList->pEntries->nEntries)
    {
        nLast = static_cast<int>(pList->pEntries->nEntries) - 1;
        const int& nCurrent = pList->nCurrent;
        if (nCurrent >= 0)
            {
                const int& nSmaller = Smaller(nCurrent, nLast);
                for (int nOnce = 1; nOnce; --nOnce) {}
                return nSmaller;
            }
    }
    return 0;
}
__forceinline Widget* FindPage(ChroniclePanel* pThis, String_CA9EE0& sName)
{
    const char* szName = sub_0000000140C2E360(reinterpret_cast<Owner_CA9EE0*>(pThis), &sName, pThis->nPage)->data;
    Widget* pPage = FindOpenPanel(szName);
    sName.Free();
    return pPage;
}
__forceinline Widget* Hold(Widget* pWidget)
{
    Widget* pHeld = pWidget;
    Widget*& pResult = pHeld;
    return pResult;
}
struct WidgetPtr
{
    Widget* p;
};
__forceinline WidgetPtr MakePtr(Widget* pWidget)
{
    WidgetPtr tPtr;
    tPtr.p = pWidget;
    return tPtr;
}
__forceinline Widget* CastList(Widget* pList)
{
    if (pList)
    {
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(sub_0000000140C8CD00());
        for (WidgetType* pType = pList->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pWanted)
                return pList;
        }
    }
    return nullptr;
}

// Goes back one step: from a list's entries to its page, from the rewards to the list, else out of the chronicle.



// Handles the controller's commands while the chronicle is open; everything else goes to the base class.
// 0x0000000140C2D000
void sub_0000000140C2D000(ChroniclePanel* pThis, Event_140C2D000* pEvent)
{
    const InputData_140C2D000* pInput = static_cast<const InputData_140C2D000*>(pEvent->pData);
    for (int nOnce = 1; nOnce; --nOnce) {}
    String_CA9EE0 sName;
    String_14007A040 sText;
    int nLast;
    if (pEvent->nEvent == 0x1E439768F7DD4594ull && !(g_0000000141E076A8 && g_0000000141E076A8->bInputHandled))
    {
        const int nCommand = pInput->nCommand;
        if (nCommand == 0x17)
        {
            FocusOwnerView* pFocused = reinterpret_cast<FocusOwnerView*>(Cast(g_0000000141E076A8->group->pFocused, sub_0000000140643200));
            if (pFocused)
            {
                Widget* pWidget = CastList(pFocused->pList);
                if (const int bList = pWidget != nullptr)
                {
                        EntryListView* pList = reinterpret_cast<EntryListView*>(pWidget);
                        if (Widget* pPage = pWidget->pParent)
                        {
                            pList->nCurrent = pList->bSaved ? pList->nSaved : 0;
                            pList->bSaved = false;
                            if (pList->pSelector)
                            {
                                pList->pSelector->SetHighlighted(nullptr);
                                pList->pSelector->SetSelected(nullptr);
                            }
                            pPage->MoveFocus(pPage->tPosition);
                            Overlay_140156960* pOverlay = reinterpret_cast<Overlay_140156960*>(sub_0000000140156960());
                            if (pOverlay)
                            {
                                if (Handler_1406013D0* pPages = pOverlay->pPages)
                                {
                                    const char* szText;
                                    {
                                        StringView_1401A9400 tKey = { "ControllerPromptCloseMenu", 25 };
                                        szText = static_cast<const char*>(sub_0000000140477D70(&tKey));
                                    }
                                    SetPrompt(pPages, szText, sText);
                                }
                            }
                            goto Handled;
                        }
                    goto Close;
                }
            }
            if (IsRewardsOpen())
            {
                {
                    const bool bShow = false;
                    const unsigned long long nEvent = HashName("ToggleRewards");
                    const unsigned long long nManager = HashName("ChroniclePanelMessage");
                    Event_140C2D000 tEvent;
                    tEvent.pData = nullptr;
                    tEvent.nManager = nManager;
                    tEvent.nEvent = nEvent;
                    tEvent.bFlag = false;
                    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), &bShow, sizeof(bShow));
                    Send(&tEvent);
                }
                RewardsView* pPage = reinterpret_cast<RewardsView*>(FindPage(pThis, sName));
                if (pPage && pPage->pFocus)
                    pPage->pFocus->MoveFocus(pPage->pFocus->tPosition);
                goto Handled;
            }
        Close:
            {
                const unsigned long long nEvent = HashName("ClosePanel");
                const unsigned long long nManager = HashName("PanelManager");
                Event_140C2D000 tEvent;
                tEvent.pData = nullptr;
                tEvent.bFlag = true;
                tEvent.nManager = nManager;
                tEvent.nEvent = nEvent;
                sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "ChroniclePanel", sizeof("ChroniclePanel"));
                tEvent.bFlag = true;
                Send(&tEvent);
            }
            sub_0000000140C2DC80(reinterpret_cast<Screen_140C2DC80*>(pThis));
            goto Handled;
        }
        if (nCommand == 0)
        {
            Widget* pTab = Cast(g_0000000141E076A8->group->pFocused, sub_00000001406034D0);
            if (!pTab)
                goto Default;
            EntryListView* pList = reinterpret_cast<EntryListView*>(sub_0000000140C2E690(reinterpret_cast<Node_140C2E690*>(pTab)));
            if (!pList)
                goto Default;
            const int nEntry = CurrentEntry(pList, nLast);
            sub_00000001406420D0(pList, nEntry, nullptr, reinterpret_cast<void*>(2));
            goto Handled;
        }
        if (nCommand >= 7 && nCommand <= 8 && IsRewardsOpen())
            goto Handled;
    }
Default:
    sub_0000000140C8D5F0(pThis, pEvent);
    return;
Handled:
    if (g_0000000141E076A8)
        g_0000000141E076A8->bInputHandled = true;
}
