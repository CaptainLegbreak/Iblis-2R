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
    char _unk0xE4[0x1CC - 0xE4];
    int nStep;                                         // +0x1CC
    char _unk0x1D0[0x08];
    unsigned long long nSteps;                         // +0x1D8

    void SetShare(float fShare);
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

// GetRect where only the position is wanted: a widget that fits its parent is at the origin.
inline D2UIRectStrc GetPlace_1406B1C80(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return D2UIRectStrc(0, 0, 0, 0);
    return pWidget->tRect;
}

// Where the linked widget stands, as a share of the room it can move in.
// 0x00000001406B1C80
static __declspec(noinline) float sub_00000001406B1C80(Splitter_1406AFFA0* pWidget)
{
    int nPosition = pWidget->nOrientation == 2 ? GetPlace_1406B1C80(pWidget->pOther).tPosition.nY : GetPlace_1406B1C80(pWidget->pOther).tPosition.nX;
    return fabsf((float)nPosition / (float)sub_00000001406AFFA0(pWidget));
}

void sub_00000001406B14A0(Splitter_1406AFFA0* pWidget, int nDirection);   // 0x00000001406B14A0

template <class T> inline const T& Clamp_1406B0110(const T& v, const T& lo, const T& hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

inline int GetOffset_1406B0110(const Splitter_1406AFFA0* pWidget)
{
    return pWidget->nOrientation == 2 ? GetPlace_1406B1C80(pWidget->pOther).tPosition.nY : GetPlace_1406B1C80(pWidget->pOther).tPosition.nX;
}

// Moves the linked widget to a share of the room it can move in, and tells the splitter which way it went.
// 0x00000001406B0110
void Splitter_1406AFFA0::SetShare(float fShare)
{
    if (fShare == sub_00000001406B1C80(this))
        return;
    const float fClamped = Clamp_1406B0110(fShare, 0.0f, 1.0f);
    const int nRoom = sub_00000001406AFFA0(this);
    D2UIWidgetStrc* const pMoved = pOther;
    const int nOld = GetOffset_1406B0110(this);
    const int nWanted = static_cast<int>(static_cast<float>(sub_00000001406AFFA0(this)) * fClamped);
    const int nNew = Clamp_1406B0110(nWanted, nRoom, 0);
    int nDirection;
    if (nOrientation == 2)
    {
        pMoved->tRect.tPosition.nY = nNew;
        nDirection = nNew - nOld <= 0;
    }
    else
    {
        pMoved->tRect.tPosition.nX = nNew;
        nDirection = (nNew - nOld <= 0) + 2;
    }
    if (static_cast<unsigned long long>(nStep) >= nSteps)
        sub_00000001406B14A0(this, nDirection);
}
