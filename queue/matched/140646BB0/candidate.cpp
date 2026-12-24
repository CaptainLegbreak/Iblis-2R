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

// 0x00000001405F8000
D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}

inline D2UIRectStrc GetRectInline_140646BB0(const D2UIWidgetStrc* pWidget, bool bFitToParent)
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct EnumType_0000000140122310
{
    char _unk0x00[0x10];
    EnumType_0000000140122310* pBase;                  // +0x10
};
EnumType_0000000140122310* sub_0000000140618850();   // 0x0000000140618850

struct Widget_140646BB0 : D2UIWidgetStrc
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
    virtual EnumType_0000000140122310* GetType();      // +0x58
};

struct Owner_688CF0;
void sub_0000000140619300(Owner_688CF0* p, float ratio, bool manual);   // 0x0000000140619300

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
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct ScrollController_140646BB0
{
    char _unk0x00[0x30];
    Widget_140646BB0* pParent;                         // +0x30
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
        return GetRectInline_140646BB0((const D2UIWidgetStrc*)this, bFitToParent);
    }
};

template <class T>
inline const T& Min_140646BB0(const T& a, const T& b)
{
    return (b < a) ? b : a;
}

template <class T>
inline const T& Clamp_140646BB0(const T& v, const T& lo, const T& hi)
{
    return (v < lo) ? lo : (hi < v) ? hi : v;
}

// 0x0000000140646BB0
void sub_0000000140646BB0(ScrollController_140646BB0* pThis, int nValue, bool bManual, bool bNotify)
{
    int nNew = Clamp_140646BB0(nValue, pThis->nMin, Min_140646BB0(pThis->nMax, pThis->nRange));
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
            nX = (int)((float)(tRect.tSize.nX - GetRectInline_140646BB0(pThumb, bThumbFits).tSize.nX) * fRatio);
        else
            nY = (int)((float)(tRect.tSize.nY - GetRectInline_140646BB0(pThumb, bThumbFits).tSize.nY) * fRatio);
        tSub.nX = nX;
        tSub.nY = nY;
    }

    Widget_140646BB0* pParent = pThis->pParent;
    if (pParent)
    {
        EnumType_0000000140122310* pWanted = sub_0000000140618850();
        for (EnumType_0000000140122310* pType = pParent->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
            {
                sub_0000000140619300((Owner_688CF0*)pParent, fRatio, bManual);
                break;
            }
        }
    }

    if (pThis->tEvent.name && pThis->tEvent.action && bNotify)
    {
        UI* pUI = g_0000000141E076A8;
        if (pUI)
            pUI->table->Emit(pUI, &pThis->tEvent);
    }
}
