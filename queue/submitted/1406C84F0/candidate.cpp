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
    char _unk0x53[0x05];
    D2UIWidgetStrc** ppChildren;                       // +0x58
    unsigned long long nChildren;                      // +0x60
    unsigned long long nChildRoom;                     // +0x68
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
inline D2UIRectStrc GetRectInlined_1406C84F0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Anchor_1406C84F0
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    Anchor_1406C84F0(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
};

struct Child_1406C84F0
{
    char _unk0x00[0x48];
    Anchor_1406C84F0 tAnchor;                          // +0x48
};

inline Anchor_1406C84F0& GetAnchor_1406C84F0(D2UIWidgetStrc* pWidget) { return reinterpret_cast<Child_1406C84F0*>(pWidget)->tAnchor; }

// Changes one half of the widget's position and keeps the other.
inline void SetPositionX_1406C84F0(D2UIWidgetStrc* pWidget, int nX)
{
    const int nY = GetRectInlined_1406C84F0(pWidget).tPosition.nY;
    pWidget->tRect.tPosition.nX = nX;
    pWidget->tRect.tPosition.nY = nY;
}
inline void SetPositionY_1406C84F0(D2UIWidgetStrc* pWidget, int nY)
{
    const int nX = GetRectInlined_1406C84F0(pWidget).tPosition.nX;
    pWidget->tRect.tPosition.nX = nX;
    pWidget->tRect.tPosition.nY = nY;
}

inline void SetAnchorX_1406C84F0(D2UIWidgetStrc* pWidget, float fX)
{
    GetAnchor_1406C84F0(pWidget) = Anchor_1406C84F0(fX, GetAnchor_1406C84F0(pWidget).fY);
}

struct Flow_1406C84F0 : D2UIWidgetStrc
{
    char _unk0x80[0x08];
    int nSpacing;                                      // +0x88
    int nDirection;                                    // +0x8C

    void AlignChildren();
};

// Lines the children up on the side the flow starts from: left, right, top or bottom.
// 0x00000001406C84F0
void Flow_1406C84F0::AlignChildren()
{
    D2UIWidgetStrc** const ppEnd = ppChildren + nChildren;
    for (D2UIWidgetStrc** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
    {
        switch (nDirection)
        {
        case 0:
        default:
            SetAnchorX_1406C84F0(*ppChild, 0.0f);
            SetPositionX_1406C84F0(*ppChild, 0);
            break;
        case 1:
            SetAnchorX_1406C84F0(*ppChild, 1.0f);
            SetPositionX_1406C84F0(*ppChild, 0);
            break;
        case 3:
            GetAnchor_1406C84F0(*ppChild).fY = 1.0f;
            SetPositionY_1406C84F0(*ppChild, 0);
            break;
        case 2:
            GetAnchor_1406C84F0(*ppChild).fY = 0.0f;
            SetPositionY_1406C84F0(*ppChild, 0);
            break;
        }
    }
}
