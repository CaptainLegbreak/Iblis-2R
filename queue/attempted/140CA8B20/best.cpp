#include <algorithm>
#include <cstring>

struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct IAllocator_1406577E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Event_140CA8B20
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18
};
struct InputData_140CA8B20
{
    char unk0x00[0x10];
    int nCommand;                           // 0x10
};

struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
};
struct Point_140CA8B20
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
    virtual void MoveFocus(Point_140CA8B20 tPosition);   // +0x98
    char unk0x08[0x28];
    Widget* pParent;                        // 0x030
    char unk0x38[0x18];
    bool bVisible;                          // 0x050
    char unk0x51[0x4F3];
    Point_140CA8B20 tPosition;              // 0x544
};
struct EntryArray_140CA8B20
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
    EntryArray_140CA8B20* pEntries;         // 0x208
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
    virtual void Send(Event_140CA8B20* pMessage);
    char unk0x08[0xB0];
    bool bInputHandled;                     // 0x0B8
    char unk0x0B9[0x17];
    PanelGroup* group;                      // 0x0D0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI*, const char*);   // 0x000000014068FC60
WidgetType* sub_00000001406B29F0();   // 0x00000001406B29F0
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_0000000140D0F660();   // 0x0000000140D0F660
EnumType_000000014014D5A0* sub_0000000140672D80();   // 0x0000000140672D80
struct Node_140CAA280;
Node_140CAA280* sub_0000000140CAA280(Node_140CAA280* pNode);   // 0x0000000140CAA280
void sub_00000001406B1890(void* pOwner, int nIndex, void* pArg1, void* pArg2);   // 0x00000001406B1890

struct Handler_140670C80;
struct StringView_140670C80;
void sub_0000000140670C80(Handler_140670C80* pThis, int nValue, const StringView_140670C80* pName);   // 0x0000000140670C80
struct Overlay_14018B0C0
{
    char unk0x000[0x440];
    Handler_140670C80* pPages;              // 0x440
};
struct Panel;
Panel* sub_000000014018B0C0();   // 0x000000014018B0C0

struct StringView_1401EB9D0
{
    const char* pData;
    unsigned long long nSize;
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140088E90() {}
    void Set(const char* szText) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), szText, *szText ? strlen(szText) : 0); }
    void Free()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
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
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Owner_CA9EE0;
String_CA9EE0* sub_0000000140CA9EE0(Owner_CA9EE0* owner, String_CA9EE0* result, int index);   // 0x0000000140CA9EE0

struct Screen_140CA97F0;
void sub_0000000140CA97F0(Screen_140CA97F0* pScreen);   // 0x0000000140CA97F0
struct ChroniclePanel
{
    char unk0x000[0x1A8];
    int nPage;                              // 0x1A8
};
bool sub_0000000140D0FFB0(ChroniclePanel* pThis, Event_140CA8B20* pEvent);   // 0x0000000140D0FFB0

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}
__forceinline void Send(Event_140CA8B20* pMessage)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator_1406577E0*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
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
    return g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, szName) : nullptr;
}
__forceinline bool IsRewardsOpen()
{
    Widget* pPanel = FindOpenPanel("ChronicleRewardsPanel");
    return pPanel && pPanel->bVisible;
}
__forceinline void SetPrompt(Handler_140670C80* pPages, const char* szText, String_140088E90& sText)
{
    if (pPages)
    {
        sText.Set(szText);
        sub_0000000140670C80(pPages, 0x17, reinterpret_cast<const StringView_140670C80*>(&sText));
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
    const char* szName = sub_0000000140CA9EE0(reinterpret_cast<Owner_CA9EE0*>(pThis), &sName, pThis->nPage)->data;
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
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(sub_0000000140D0F660());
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
// 0x0000000140CA8B20
void sub_0000000140CA8B20(ChroniclePanel* pThis, Event_140CA8B20* pEvent)
{
    const InputData_140CA8B20* pInput = static_cast<const InputData_140CA8B20*>(pEvent->pData);
    for (int nOnce = 1; nOnce; --nOnce) {}
    String_CA9EE0 sName;
    String_140088E90 sText;
    int nLast;
    if (pEvent->nEvent == 0x1E439768F7DD4594ull && !(g_0000000141EF6910 && g_0000000141EF6910->bInputHandled))
    {
        const int nCommand = pInput->nCommand;
        if (nCommand == 0x17)
        {
            FocusOwnerView* pFocused = reinterpret_cast<FocusOwnerView*>(Cast(g_0000000141EF6910->group->pFocused, sub_00000001406B29F0));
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
                            Overlay_14018B0C0* pOverlay = reinterpret_cast<Overlay_14018B0C0*>(sub_000000014018B0C0());
                            if (pOverlay)
                            {
                                if (Handler_140670C80* pPages = pOverlay->pPages)
                                {
                                    const char* szText;
                                    {
                                        StringView_1401EB9D0 tKey = { "ControllerPromptCloseMenu", 25 };
                                        szText = static_cast<const char*>(sub_00000001404C3C50(&tKey));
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
                    Event_140CA8B20 tEvent;
                    tEvent.pData = nullptr;
                    tEvent.nManager = nManager;
                    tEvent.nEvent = nEvent;
                    tEvent.bFlag = false;
                    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), &bShow, sizeof(bShow));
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
                Event_140CA8B20 tEvent;
                tEvent.pData = nullptr;
                tEvent.bFlag = true;
                tEvent.nManager = nManager;
                tEvent.nEvent = nEvent;
                sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "ChroniclePanel", sizeof("ChroniclePanel"));
                tEvent.bFlag = true;
                Send(&tEvent);
            }
            sub_0000000140CA97F0(reinterpret_cast<Screen_140CA97F0*>(pThis));
            goto Handled;
        }
        if (nCommand == 0)
        {
            Widget* pTab = Cast(g_0000000141EF6910->group->pFocused, sub_0000000140672D80);
            if (!pTab)
                goto Default;
            EntryListView* pList = reinterpret_cast<EntryListView*>(sub_0000000140CAA280(reinterpret_cast<Node_140CAA280*>(pTab)));
            if (!pList)
                goto Default;
            const int nEntry = CurrentEntry(pList, nLast);
            sub_00000001406B1890(pList, nEntry, nullptr, reinterpret_cast<void*>(2));
            goto Handled;
        }
        if (nCommand >= 7 && nCommand <= 8 && IsRewardsOpen())
            goto Handled;
    }
Default:
    sub_0000000140D0FFB0(pThis, pEvent);
    return;
Handled:
    if (g_0000000141EF6910)
        g_0000000141EF6910->bInputHandled = true;
}
