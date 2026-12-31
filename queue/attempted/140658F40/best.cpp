namespace
{
// The array's iterator: a pointer in a class of its own, as the original's container has it.
template <class T>
struct ArrayIterator
{
    T* p;
    ArrayIterator(T* pItem) : p(pItem) {}
    T& operator*() const { return *p; }
    ArrayIterator& operator++() { ++p; return *this; }
    bool operator!=(const ArrayIterator& tOther) const { return p != tOther.p; }
};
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
// 0x00000001405F8000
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
inline D2UIRectStrc GetRectInlined_140658F40(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

// GetRect for a widget whose fitToParent flag has been read already.
inline D2UIRectStrc GetRect_140658F40(const D2UIWidgetStrc* pWidget, bool bFitToParent)
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

// Moves the widget along y and keeps its x.
inline void SetPositionY_140658F40(D2UIWidgetStrc* pWidget, bool bFitToParent, int nY)
{
    D2UIPointStrc& tTo = pWidget->tRect.tPosition;
    const int nX = GetRect_140658F40(pWidget, bFitToParent).tPosition.nX;
    tTo.nX = nX;
    tTo.nY = nY;
}

struct Shown_140658F40
{
    char _unk0x00[0x51];
    bool bShown;                                       // +0x51
};

struct Flow_140658F40 : D2UIWidgetStrc
{
    char _unk0x80[0x08];
    int nSpacing;                                      // +0x88
    int nDirection;                                    // +0x8C

    void PlaceChildrenInColumn();
};

// Puts the children that show under each other, downwards or upwards.
// 0x0000000140658F40
void Flow_140658F40::PlaceChildrenInColumn()
{
    D2UIWidgetStrc* pLast = nullptr;
    D2UIWidgetStrc** const ppEnd = ppChildren + nChildren;
    for (ArrayIterator<D2UIWidgetStrc*> ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
    {
        D2UIWidgetStrc* pChild = *ppChild;
        if (!reinterpret_cast<const Shown_140658F40*>(pChild)->bShown)
            continue;
        const int nSide = nDirection;
        if (!pLast)
        {
            const bool bFits = pChild->bFitToParent;
            int nY;
            if (nSide == 2)
                nY = 0;
            else
                nY = -GetRect_140658F40(pChild, bFits).tSize.nY;
            SetPositionY_140658F40(pChild, bFits, nY);
        }
        else
        {
            bool bFits;
            int nY;
            if (nSide == 2)
            {
                const D2UIRectStrc tLast = GetRectInlined_140658F40(pLast);
                nY = tLast.tPosition.nY + tLast.tSize.nY + nSpacing;
                bFits = pChild->bFitToParent;
            }
            else
            {
                bFits = pChild->bFitToParent;
                const D2UIRectStrc tOwn = GetRect_140658F40(pChild, bFits);
                nY = GetRectInlined_140658F40(pLast).tPosition.nY - nSpacing - tOwn.tSize.nY;
            }
            SetPositionY_140658F40(pChild, bFits, nY);
        }
        pLast = *ppChild;
    }
}
