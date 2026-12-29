// The link knew which registers this one leaves alone.
namespace Known_1400932B0
{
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
}
struct OptionalInt_140C567B0
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    OptionalInt_140C567B0() : bHasValue(false) {}
};
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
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
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
    char pad008[0x6E8 - 0x08];
    int nFrame;                             // 0x6E8
    int nPressedFrame;                      // 0x6EC
};
struct Panel_1401EFF80
{
    char pad000[0x189];
    bool bWaiting;                          // 0x189
};
struct TradeEvent_1401EF3D0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
};
Widget* sub_00000001405F7C10(Widget* pObject, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same object under the type this unit uses
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
void sub_00000001405FE410(Widget* pObject, int nFirst, int nSecond, const OptionalInt_140C567B0& tThird, const OptionalInt_140C567B0& tFourth);   // 0x00000001405FE410
// iblis: differs the same object under the type this unit uses
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct IdObjectMap_1400DD120;
void sub_00000001400DCEF0(IdObjectMap_1400DD120& tMap, unsigned long long nKey, const void* pSource);   // 0x00000001400DCEF0
void sub_000000014015F9E0();   // 0x000000014015F9E0
// iblis: differs no caller here passes the parameter that its body only uses as a home slot
bool sub_000000014015BF20();   // 0x000000014015BF20
void sub_000000014015C570();   // 0x000000014015C570
void sub_00000001401EFF80(Panel_1401EFF80* pPanel);   // 0x00000001401EFF80
void sub_00000001401EF9A0(Panel_1401EFF80* pPanel, TradeEvent_1401EF3D0* pEvent);   // 0x00000001401EF9A0
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0
struct UI
{
    char pad000[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline Widget* UI_CastWidget(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}

inline void SetFlag(void* pMap, unsigned long long nKey, bool bValue)
{
    sub_00000001400DCEF0(*static_cast<IdObjectMap_1400DD120*>(pMap), nKey, &bValue);
}

inline void SetPressed(Widget* pWidget)
{
    sub_00000001405FE410(pWidget, pWidget->nPressedFrame, pWidget->nFrame, OptionalInt_140C567B0(), OptionalInt_140C567B0());
}
inline void UI_Consume()
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->pending = true;
}
// Our side is ready to trade; a second press takes that back.
inline void SetReady(Panel_1401EFF80* pPanel)
{
    if (Widget* pReady = UI_CastWidget(sub_00000001405F7C10(reinterpret_cast<Widget*>(pPanel), "ready_us"), sub_00000001405FC760))
    {
        void* pMap = g_0000000141E076B0;
        const unsigned long long nKey = 0x69d7b777a08f2e84ull;
        if (Known_1400932B0::sub_00000001400932B0((const Known_1400932B0::Map_1400932B0*)pMap, nKey))
        {
            sub_00000001401EFF80(pPanel);
            return;
        }
        SetFlag(pMap, nKey, true);
        sub_000000014015F9E0();
        if (!pPanel->bWaiting)
        {
            SetPressed(pReady);
            pPanel->bWaiting = true;
        }
    }
}
inline void OnTradeAction(Panel_1401EFF80* pPanel, TradeEvent_1401EF3D0* pEvent)
{
    switch (pEvent->nAction)
    {
    case 0xB85774DC5D18FF0Full:
        SetReady(pPanel);
        UI_Consume();
        return;
    case 0x5E8250FB85D64C23ull:
        if (!sub_000000014015BF20())
            sub_000000014015C570();
        UI_Consume();
        return;
    }
}

// Runs the trade panel's messages: the ready button, the cancel button, and what the panel's children are told.
// 0x00000001401EF3D0
void sub_00000001401EF3D0(Panel_1401EFF80* pPanel, TradeEvent_1401EF3D0* pEvent)
{
    if (Known_1400932B0::sub_00000001400932B0((const Known_1400932B0::Map_1400932B0*)g_0000000141E076B0, 0x58A6C9ACC4942E9Cull))
    {
        switch (pEvent->nTarget)
        {
        case 0x6A0DBD356960D630ull:
            OnTradeAction(pPanel, pEvent);
            return;
        case 0x4AE067C6248B6042ull:
            sub_00000001401EF9A0(pPanel, pEvent);
            return;
        default:
            sub_00000001405F7FA0(reinterpret_cast<Widget*>(pPanel), pEvent);
        }
    }
}
