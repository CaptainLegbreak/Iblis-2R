// Sets the scroll controller's value (clamped to its range), moves the thumb to match, tells a scroll-controller
// parent the new ratio, and sends the controller's event when asked to and one is set.

struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

namespace
{
struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70

    __declspec(noinline) D2UIRectStrc GetRect() const;
};
}

// 0x0000000140667940
D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}

inline D2UIRectStrc GetRectInline_1406B6360(const D2UIWidgetStrc* pWidget, bool bFitToParent)
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct EnumType_000000014014D5A0
{
    char _unk0x00[0x10];
    EnumType_000000014014D5A0* pBase;                  // +0x10
};
EnumType_000000014014D5A0* sub_0000000140688240();   // 0x0000000140688240

struct Widget_1406B6360 : D2UIWidgetStrc
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual EnumType_000000014014D5A0* GetType();      // +0x58
};

struct Owner_688CF0;
void sub_0000000140688CF0(Owner_688CF0* p, float ratio, bool manual);   // 0x0000000140688CF0

struct Event_688CF0
{
    unsigned long long name, action;
    void* holder;
    bool valid;
};
struct UI
{
    struct VTable
    {
        void* slots[4];
        void (*Emit)(UI*, Event_688CF0*);
    }* table;
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct ScrollController_1406B6360
{
    char _unk0x00[0x30];
    Widget_1406B6360* pParent;                         // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70
    char _unk0x80[0x580 - 0x80];
    D2UIWidgetStrc* pThumb;                            // +0x580
    bool bHorizontal;                                  // +0x588
    char _unk0x589[7];
    Event_688CF0 tEvent;                               // +0x590
    char _unk0x5B0[8];
    int nRange;                                        // +0x5B8
    int nMin;                                          // +0x5BC
    int nMax;                                          // +0x5C0
    int nValue;                                        // +0x5C4

    D2UIRectStrc GetRect() const
    {
        return GetRectInline_1406B6360((const D2UIWidgetStrc*)this, bFitToParent);
    }
};

template <class T>
inline const T& Min_1406B6360(const T& a, const T& b)
{
    return (b < a) ? b : a;
}

template <class T>
inline const T& Clamp_1406B6360(const T& v, const T& lo, const T& hi)
{
    return (v < lo) ? lo : (hi < v) ? hi : v;
}

// 0x00000001406B6360
void sub_00000001406B6360(ScrollController_1406B6360* pThis, int nValue, bool bManual, bool bNotify)
{
    int nNew = Clamp_1406B6360(nValue, pThis->nMin, Min_1406B6360(pThis->nMax, pThis->nRange));
    if (pThis->nValue == nNew)
        return;

    pThis->nValue = nNew;
    float fRatio = (float)(nNew - pThis->nMin) / (float)(pThis->nMax - pThis->nMin);

    D2UIWidgetStrc* pThumb = pThis->pThumb;
    auto& tSub = pThumb->tRect.tPosition;
    if (pThumb)
    {
        // the thumb's rectangle as GetRect gives it; only its position is used, so a fitted thumb needs no parent
        const bool bThumbFits = pThumb->bFitToParent;
        D2UIRectStrc tThumbRect;
        if (bThumbFits)
            tThumbRect.tPosition = D2UIPointStrc(0, 0);
        else
            tThumbRect = pThumb->tRect;
        int nX = tThumbRect.tPosition.nX;
        int nY = tThumbRect.tPosition.nY;
        D2UIRectStrc tRect = pThis->GetRect();
        if (pThis->bHorizontal)
            nX = (int)((float)(tRect.tSize.nX - GetRectInline_1406B6360(pThumb, bThumbFits).tSize.nX) * fRatio);
        else
            nY = (int)((float)(tRect.tSize.nY - GetRectInline_1406B6360(pThumb, bThumbFits).tSize.nY) * fRatio);
        tSub.nX = nX;
        tSub.nY = nY;
    }

    Widget_1406B6360* pParent = pThis->pParent;
    if (pParent)
    {
        EnumType_000000014014D5A0* pWanted = sub_0000000140688240();
        for (EnumType_000000014014D5A0* pType = pParent->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
            {
                sub_0000000140688CF0((Owner_688CF0*)pParent, fRatio, bManual);
                break;
            }
        }
    }

    if (pThis->tEvent.name && pThis->tEvent.action && bNotify)
    {
        UI* pUI = g_0000000141EF6910;
        if (pUI)
            pUI->table->Emit(pUI, &pThis->tEvent);
    }
}
