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
    char _unk0x53[0x5];
    D2UIWidgetStrc** ppChildren;                       // +0x58
    unsigned long long nChildren;                      // +0x60
    char _unk0x68[0x8];
    D2UIRectStrc tRect;                                // +0x70

    D2UIRectStrc GetRect() const;

    D2UIWidgetStrc* GetChild(int nIndex) const
    {
        if (nIndex >= 0 && (unsigned long long)(unsigned int)nIndex < nChildren)
            return ppChildren[nIndex];
        return nullptr;
    }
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

static inline D2UIRectStrc GetRect_140CCEB10(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return pWidget->tRect;
}

struct Layout_140CCEB10
{
    void sub_0000000140CCEB10(D2UIWidgetStrc* pWidget, const D2UIPointStrc& tCell, const D2UIPointStrc& tGap);
};

// Lays the widget's children out in rows of equal cells: as many cells per row as fit the widget's width, each row
// centred, rows stacked from the top.
// 0x0000000140CCEB10
void Layout_140CCEB10::sub_0000000140CCEB10(D2UIWidgetStrc* pWidget, const D2UIPointStrc& tCell, const D2UIPointStrc& tGap)
{
    int nCount = (int)pWidget->nChildren;
    if (nCount <= 0)
        return;
    int nStepX = tGap.nX + tCell.nX;
    int nStepY = tCell.nY + tGap.nY;
    int nWidth = GetRect_140CCEB10(pWidget).tSize.nX;
    int nPerRow = 0;
    for (int x = nStepX + tCell.nX; x < nWidth; x += nStepX)
        ++nPerRow;
    int nLast = nCount - 1;
    int nEnd = nLast < nPerRow ? nLast : nPerRow;
    int nY = 0;
    int nStart = 0;
    do
    {
        int nX = (nWidth - (nEnd - nStart + 1) * tCell.nX - (nEnd - nStart) * tGap.nX) / 2;
        for (int i = nStart; i <= nEnd; ++i)
        {
            D2UIWidgetStrc* pChild = pWidget->GetChild(i);
            pChild->tRect.tPosition.nX = nX;
            nX += nStepX;
            pChild->tRect.tPosition.nY = nY;
        }
        nStart = nEnd + 1;
        nEnd = nStart + nPerRow;
        if (nLast < nEnd)
            nEnd = nLast;
        nY += nStepY;
    } while (nStart < nCount);
}
