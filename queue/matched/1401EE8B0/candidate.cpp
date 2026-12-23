// iblis: std:c++17
// Asks a question in the notification panel: opens the panel, and shows the question or, when one is shown already, queues it.
extern "C" unsigned long long __cdecl strlen(const char* szText);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(strlen)
inline unsigned long long Length_1401EE8B0(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Event_1401EE8B0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401EE8B0* pEvent);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_1401EE8B0* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_1401EE8B0(Event_1401EE8B0& tEvent, const char* szEvent, const char* szPanel,
                                unsigned long long nSize)
{
    auto nEvent = HashName(szEvent);
    auto nManager = HashName("PanelManager");
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_1401EE8B0(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_1401EE8B0(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_1401EE8B0(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct String_140035890
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
};
struct String_14008D9D0;
String_14008D9D0* sub_000000014008D9D0(String_14008D9D0* p, String_140035890* q);   // 0x000000014008D9D0
// iblis: differs the string takes the other's storage over; the length of its buffer is not part of the call
// A string with 256 bytes of its own; the top bit of its capacity marks storage it does not own.
struct String_1401EE8B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x100];                    // 0x18

    explicit String_1401EE8B0(const char* szText)
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = '\0';
        unsigned long long nLength = Length_1401EE8B0(szText);
        nCapacity = 0xFF;
        bNotOwned = 1;
        reinterpret_cast<String_140035890*>(this)->reserve(nLength);
        if (nLength)
            memcpy(pData, szText, nLength);
        pData[nLength] = '\0';
        nSize = nLength;
    }
    String_1401EE8B0(String_1401EE8B0&& tOther)
    {
        sub_000000014008D9D0(reinterpret_cast<String_14008D9D0*>(this), reinterpret_cast<String_140035890*>(&tOther));
    }
    ~String_1401EE8B0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// A message to send, with the data that it owns.
struct Message_1401EE8B0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18

    Message_1401EE8B0(Message_1401EE8B0&& tOther)
        : nManager(tOther.nManager), nEvent(tOther.nEvent), pData(Take(tOther.pData)), bOwned(tOther.bOwned)
    {
    }
    static void* Take(void*& pFrom)
    {
        void* pTaken = pFrom;
        pFrom = nullptr;
        return pTaken;
    }
    ~Message_1401EE8B0()
    {
        if (pData)
            (&g_0000000141A87F18)->Free(pData);
    }
};
struct Question_1401EE8B0
{
    Message_1401EE8B0 tConfirm;             // 0x00
    String_1401EE8B0 tPrompt;               // 0x20

    Question_1401EE8B0(Message_1401EE8B0&& tMessage, const char* szPrompt)
        : tConfirm(static_cast<Message_1401EE8B0&&>(tMessage)), tPrompt(szPrompt)
    {
    }
    Question_1401EE8B0(Question_1401EE8B0&& tOther)
        : tConfirm(static_cast<Message_1401EE8B0&&>(tOther.tConfirm)), tPrompt(static_cast<String_1401EE8B0&&>(tOther.tPrompt))
    {
    }
};
inline void* operator new(size_t, void* pPlace) { return pPlace; }
struct Element_1401EEE60;
struct Deque_1401EEE60;
Element_1401EEE60* sub_00000001401EEE60(Deque_1401EEE60* pThis);   // 0x00000001401EEE60
struct Queue_1401EE8B0
{
    unsigned long long aWords[4];

    void PushBack(Question_1401EE8B0&& tQuestion)
    {
        new (sub_00000001401EEE60(reinterpret_cast<Deque_1401EEE60*>(this))) Question_1401EE8B0(static_cast<Question_1401EE8B0&&>(tQuestion));
    }
};
struct Dialog_1401EE8B0 : Widget
{
    char pad68[0x199 - 0x68];
    bool bShown;                            // 0x199
    char pad19A[0x1B0 - 0x19A];
    Queue_1401EE8B0 tQueue;                    // 0x1B0
};
struct Dialog_1401EEB50
{
    void sub_00000001401EEB50(const char* szPrompt, Message_1401EE8B0&& tConfirm);   // 0x00000001401EEB50
};
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_00000001401ED9D0();   // 0x00000001401ED9D0
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

// Whether a widget's type is, or derives from, the wanted one.
inline Widget* As_1401EE8B0(Widget* pWidget, WidgetType* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}
// 0x00000001401EE8B0
void sub_00000001401EE8B0(const char* szPrompt, Message_1401EE8B0* pConfirm)
{
    Event_1401EE8B0 tEvent;
    OPEN_PANEL(tEvent, "NotificationPanel");
    if (!g_0000000141EF6910)
        return;
    Widget* pPanel = sub_000000014068FC60(g_0000000141EF6910, "NotificationPanel");
    if (!pPanel)
        return;
    Dialog_1401EE8B0* pDialog = static_cast<Dialog_1401EE8B0*>(As_1401EE8B0(pPanel, reinterpret_cast<WidgetType*>(sub_00000001401ED9D0())));
    if (!pDialog)
        return;
    if (pDialog->bShown)
    {
        pDialog->tQueue.PushBack(Question_1401EE8B0(static_cast<Message_1401EE8B0&&>(*pConfirm), szPrompt));
    }
    else
    {
        reinterpret_cast<Dialog_1401EEB50*>(pDialog)->sub_00000001401EEB50(szPrompt, static_cast<Message_1401EE8B0&&>(*pConfirm));
        pDialog->bShown = true;
    }
}
