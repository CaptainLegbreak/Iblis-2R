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

    __declspec(noinline) D2UIRectStrc GetRect() const;

    __forceinline D2UIRectStrc GetRectInline() const
    {
        if (bFitToParent)
        {
            const D2UIRectStrc tParentRect = pParent->GetRect();
            return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
        }
        return tRect;
    }
};

// The widget's own rectangle getter, in the unit so the caller sees which registers it leaves alone.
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

struct Panel_140CC1CF0
{
    char _unk0x000[0xCA0];
    D2UIWidgetStrc** ppWidgets;                        // +0xCA0
    unsigned long long nWidgets;                       // +0xCA8
};

// Walks the panel's widgets from nStart, forwards or backwards, while they stay on nStart's row, and returns the
// one whose x is nearest to nX (the first found on a tie).
// 0x0000000140CC1CF0
D2UIWidgetStrc* sub_0000000140CC1CF0(Panel_140CC1CF0* pPanel, int nX, int nStart, bool bForward)
{
    D2UIWidgetStrc* pBest = nullptr;
    int nBest = 0x7FFFFFFF;
    const int nStep = bForward * 2 - 1;
    for (int i = nStart; i >= 0; i += nStep)
    {
        if ((unsigned int)i >= pPanel->nWidgets)
            break;
        D2UIWidgetStrc* pWidget = pPanel->ppWidgets[i];
        const D2UIRectStrc tRect = pWidget->GetRectInline();
        const D2UIRectStrc tStart = pPanel->ppWidgets[nStart]->GetRectInline();
        if (tRect.tPosition.nY != tStart.tPosition.nY)
            break;
        int nDistance = nX - tRect.tPosition.nX;
        if (nDistance < 0)
            nDistance = -nDistance;
        if (!pBest || nDistance < nBest)
        {
            pBest = pWidget;
            nBest = nDistance;
        }
    }
    return pBest;
}
