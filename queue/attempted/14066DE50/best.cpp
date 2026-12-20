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

    __declspec(noinline) D2UIRectStrc GetRect() const;   // 0x0000000140667940
};

D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}

// non-original: call-site copies of verified GetRect that keep the original LTCG inline level. LTCG knew the member
// writes no memory, so the fit flag is read once per widget and an unused parent rectangle is not fetched at all.
static __forceinline D2UIRectStrc InlineRect_14066DE50(const D2UIWidgetStrc* pWidget, bool bFitToParent)
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return pWidget->tRect;
}

static __forceinline D2UIPointStrc InlinePosition_14066DE50(const D2UIWidgetStrc* pWidget)
{
    D2UIRectStrc tRect;
    if (pWidget->bFitToParent)
        tRect.tPosition = D2UIPointStrc(0, 0);
    else
        tRect = pWidget->tRect;
    return tRect.tPosition;
}

struct Panel_14066DE50 : D2UIWidgetStrc
{
    char _unk0x80[0x579 - 0x80];
    bool bFocusable;                                   // +0x579
    char _unk0x57A[0x580 - 0x57A];
    D2UIWidgetStrc tContent;                           // +0x580
    char _unk0x600[0x610 - 0x600];
    int n610;                                          // +0x610
    char _unk0x614[0x6EC - 0x614];
    int n6EC;                                          // +0x6EC
    char _unk0x6F0[0x718 - 0x6F0];
    D2UIWidgetStrc tView;                              // +0x718
    char _unk0x798[0x948 - 0x798];
    D2UIPointStrc tOffsetA;                            // +0x948
    D2UIPointStrc tOffsetB;                            // +0x950
    char _unk0x958[0x9C0 - 0x958];
    D2UIPointStrc tOffsetC;                            // +0x9C0
    D2UIPointStrc tMargin;                             // +0x9C8
    char _unk0x9D0[0xA70 - 0x9D0];
    bool bFixedWidth;                                  // +0xA70
    char _unk0xA71[0xA78 - 0xA71];
    D2UIRectStrc tLastRect;                            // +0xA78
};

struct Focus_14066DE50
{
    char _unk0x00[0x178];
    Panel_14066DE50* pPanel;                           // +0x178
};

struct UIState_14066DE50
{
    char _unk0x00[0xD0];
    Focus_14066DE50* pFocus;                           // +0xD0
};

extern UIState_14066DE50* g_0000000141EF6910;   // 0x0000000141EF6910

// Lays out the panel: optionally sizes it to its content, sizes the content to the panel, and fits the view into the
// space left after its position and margin.
// 0x000000014066DE50
void sub_000000014066DE50(Panel_14066DE50* pPanel, bool bFitContent)
{
    if (bFitContent)
    {
        const bool bContentFits = pPanel->tContent.bFitToParent;
        if (!pPanel->bFixedWidth)
            pPanel->tRect.tSize.nX = InlineRect_14066DE50(&pPanel->tContent, bContentFits).tSize.nX;
        pPanel->tRect.tSize.nY = InlineRect_14066DE50(&pPanel->tContent, bContentFits).tSize.nY;
    }
    const bool bFits = pPanel->bFitToParent;
    const D2UIRectStrc tRect = InlineRect_14066DE50(pPanel, bFits);
    pPanel->tContent.tRect.tSize.nX = tRect.tSize.nX;
    pPanel->tContent.tRect.tSize.nY = tRect.tSize.nY;
    const D2UIPointStrc tViewPosition = InlinePosition_14066DE50(&pPanel->tView);
    const D2UIPointStrc tSize = InlineRect_14066DE50(pPanel, bFits).tSize;
    int nWidth = tSize.nX - tViewPosition.nX - pPanel->tMargin.nX;
    int nHeight = tSize.nY - tViewPosition.nY - pPanel->tMargin.nY;
    pPanel->tView.tRect.tSize.nX = nWidth > 0 ? nWidth : 0;
    pPanel->tView.tRect.tSize.nY = nHeight > 0 ? nHeight : 0;
    if (pPanel->bFocusable && g_0000000141EF6910->pFocus->pPanel == pPanel)
        pPanel->n610 = pPanel->n6EC;
    pPanel->tView.tRect.tPosition.nX = pPanel->tOffsetB.nX + pPanel->tOffsetA.nX + pPanel->tOffsetC.nX;
    pPanel->tView.tRect.tPosition.nY = pPanel->tOffsetB.nY + pPanel->tOffsetA.nY + pPanel->tOffsetC.nY;
    pPanel->tLastRect = tRect;
}
