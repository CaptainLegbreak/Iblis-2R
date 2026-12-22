// D2UI\src\Widget.cpp
// The rectangle covering a widget's visible children and everything under them, in this widget's space: each
// child's own rectangle joined with its children's, scaled by the child's scale.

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

inline int Min_140667990(const int& a, const int& b)
{
    return !(b < a) ? a : b;
}

inline int Max_140667990(const int& a, const int& b)
{
    return a < b ? b : a;
}

inline D2UIRectStrc Union_140667990(const D2UIRectStrc& tA, const D2UIRectStrc& tB)
{
    const int nX = Min_140667990(tA.tPosition.nX, tB.tPosition.nX);
    const int nY = Min_140667990(tA.tPosition.nY, tB.tPosition.nY);
    const int nRight = Max_140667990(tA.tPosition.nX + tA.tSize.nX, tB.tPosition.nX + tB.tSize.nX);
    const int nBottom = Max_140667990(tA.tPosition.nY + tA.tSize.nY, tB.tPosition.nY + tB.tSize.nY);
    return D2UIRectStrc(nX, nY, nRight - nX, nBottom - nY);
}

namespace
{
struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x19];
    bool bVisible;                                     // +0x51
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x5];
    D2UIWidgetStrc** ppChildren;                       // +0x58
    unsigned long long nChildren;                      // +0x60
    char _unk0x68[0x8];
    D2UIRectStrc tRect;                                // +0x70
    float fScale;                                      // +0x80

    D2UIRectStrc GetRect() const;
    D2UIRectStrc GetChildrenRect() const;
};

// 0x0000000140667940
inline D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}

// 0x0000000140667990
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetChildrenRect() const
{
    D2UIRectStrc tResult(0, 0, 0, 0);
    bool bFirst = true;
    D2UIWidgetStrc* const* ppEnd = ppChildren + nChildren;
    for (D2UIWidgetStrc** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if (!(*ppChild)->bVisible)
            continue;

        D2UIRectStrc tChildren = (*ppChild)->GetChildrenRect();
        const D2UIWidgetStrc* pChild = *ppChild;
        D2UIRectStrc tRect = pChild->GetRect();
        tChildren.tPosition.nY += tRect.tPosition.nY;
        auto tPosition = tRect.tPosition;
        tChildren.tPosition.nX += tPosition.nX;
        const D2UIRectStrc tBounds = Union_140667990(tRect, tChildren);
        const float fScale = pChild->fScale;
        tRect = D2UIRectStrc((int)(tBounds.tPosition.nX * fScale), (int)(tBounds.tPosition.nY * fScale),
            (int)(tBounds.tSize.nX * fScale), (int)(tBounds.tSize.nY * fScale));
        if (bFirst)
        {
            tResult = tRect;
            bFirst = false;
        }
        else
        {
            tResult = Union_140667990(tResult, tRect);
        }
    }

    return tResult;
}

}
extern "C" float __cdecl roundf(float fValue);

// A widget that scrolls its content along one axis.
struct ScrollWidget_1406809B0 : D2UIWidgetStrc
{
    char _unk0x88[0x8];
    D2UIWidgetStrc* pContent;                          // +0x90
    char _unk0x98[0x30];
    bool bAlignEnd;                                    // +0xC8
    char _unk0xC9[0x3B];
    int nDirection;                                    // +0x104, 1 = horizontal

    void SetScroll(float fPosition);
};

// Moves the content to a position from 0 to 1: the part that doesn't fit, scaled and rounded, goes out at the start.
// 0x00000001406809B0
void ScrollWidget_1406809B0::SetScroll(float fPosition)
{
    const int nAxis = nDirection;
    const D2UIRectStrc tContentRect = pContent->GetChildrenRect();
    const D2UIPointStrc& tContent = tContentRect.tSize;
    const D2UIPointStrc tOwn = GetRect().tSize;
    if (nAxis == 1)
    {
        D2UIWidgetStrc* pWidget = pContent;
        if (tContent.nX > tOwn.nX)
        {
            pWidget->tRect.tPosition.nX = -(int)roundf((float)(tContent.nX - tOwn.nX) * fPosition);
            return;
        }
        pWidget->tRect.tPosition.nX = 0;
        return;
    }
    const int nHeight = tOwn.nY;
    if (tContent.nY > nHeight)
        pContent->tRect.tPosition.nY = -(int)roundf((float)(tContent.nY - nHeight) * fPosition);
    else if (bAlignEnd)
        pContent->tRect.tPosition.nY = nHeight - tContent.nY;
    else
        pContent->tRect.tPosition.nY = 0;
}
