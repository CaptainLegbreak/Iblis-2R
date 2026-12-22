#include <math.h>
namespace
{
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

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70

    D2UIRectStrc GetRect() const;
};

// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did: a fitToParent widget has its parent's size at the origin, any other one its own position and size.
// 0x0000000140667940
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}

// GetRect, as LTCG inlined it into its callers one level deep.
inline D2UIRectStrc GetRectInlined_1406AFFA0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Splitter_1406AFFA0 : D2UIWidgetStrc
{
    char _unk0x80[0xD8 - 0x80];
    D2UIWidgetStrc* pOther;                            // +0xD8
    int nOrientation;                                  // +0xE0
};

namespace
{
// Returns how much larger the widget is than its linked widget, in height for orientation 2 and in width otherwise.
// The verified getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001406AFFA0
__declspec(noinline) int sub_00000001406AFFA0(Splitter_1406AFFA0* pWidget)
{
    if (pWidget->nOrientation == 2)
    {
        int nHeight = GetRectInlined_1406AFFA0(pWidget).tSize.nY;
        return nHeight - GetRectInlined_1406AFFA0(pWidget->pOther).tSize.nY;
    }
    return GetRectInlined_1406AFFA0(pWidget).tSize.nX - GetRectInlined_1406AFFA0(pWidget->pOther).tSize.nX;
}
}

namespace
{
// GetRect where only the position is wanted: a widget that fits its parent is at the origin.
inline D2UIRectStrc GetPlace_1406B1C80(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return D2UIRectStrc(0, 0, 0, 0);
    return pWidget->tRect;
}

// Where the linked widget stands, as a share of the room it can move in.
// 0x00000001406B1C80
__declspec(noinline) float sub_00000001406B1C80(Splitter_1406AFFA0* pWidget)
{
    int nPosition = pWidget->nOrientation == 2 ? GetPlace_1406B1C80(pWidget->pOther).tPosition.nY : GetPlace_1406B1C80(pWidget->pOther).tPosition.nX;
    return fabsf((float)nPosition / (float)sub_00000001406AFFA0(pWidget));
}
}

class Child_1406AF460
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update();

    char pad08[0x48];
    bool bActive;                           // 0x50
};

struct Owner_688CF0;
struct Object_1406AF460
{
    char pad00[0x58];
    Child_1406AF460** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0xC0 - 0x68];
    Owner_688CF0* pScroll;           // 0xC0
};

struct Owner_6B2930;
void sub_00000001406B2930(Owner_6B2930* owner);   // 0x00000001406B2930
void sub_0000000140688CF0(Owner_688CF0* p, float ratio, bool manual);   // 0x0000000140688CF0

inline void Scroll_1406AF460(Owner_688CF0* p, float fRatio) { sub_0000000140688CF0(p, fRatio, true); }
inline void ScrollB_1406AF460(Owner_688CF0* p, float fRatio, bool b) { sub_0000000140688CF0(p, fRatio, b); }
// Updates the active children; the first time, looks up the scroll controller and gives it the current position.
// 0x00000001406AF460
void sub_00000001406AF460(Object_1406AF460* pObject)
{
    Child_1406AF460** ppEnd = pObject->ppChildren + pObject->nChildren;
    for (Child_1406AF460** ppChild = pObject->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->bActive)
            (*ppChild)->Update();
    }

    if (!pObject->pScroll)
    {
        sub_00000001406B2930(reinterpret_cast<Owner_6B2930*>(pObject));
        if (Owner_688CF0* pScroll = pObject->pScroll)
        {
            float fRatio = sub_00000001406B1C80(reinterpret_cast<Splitter_1406AFFA0*>(pObject));
            sub_0000000140688CF0(pScroll, fRatio, true);
        }
    }
}
