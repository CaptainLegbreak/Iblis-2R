// Fits a scaled widget to its parent: its size is the parent's divided by its scale, and its child widget is centred
// horizontally in it. D2UIWidgetStrc::GetRect is defined here as verified (0x140667940); LTCG inlined its first
// level at each call here, leaving the recursive call to the parent.
// internal linkage, as within LTCG: the compiler sees GetRect's real register use across its calls
namespace {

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
    __declspec(noalias) D2UIRectStrc GetRect() const;
};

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

struct D2UIScaledWidgetStrc : D2UIWidgetStrc
{
    float fScale;                                      // +0x80
    char _unk0x84[0x74];
    D2UIWidgetStrc tChild;                             // +0xF8
    void FitToParent();
};

// 0x0000000140D500D0
void D2UIScaledWidgetStrc::FitToParent()
{
    D2UIWidgetStrc* pParentWidget = pParent;
    if (!pParentWidget)
        return;
    const float fCurrentScale = fScale;
    const D2UIRectStrc tParentRect = pParentWidget->GetRect();
    tRect.tSize.nX = (int)(tParentRect.tSize.nX / fCurrentScale);
    tRect.tSize.nY = (int)(tParentRect.tSize.nY / fCurrentScale);
    const int nWidth = GetRect().tSize.nX;
    tChild.tRect.tPosition.nX = (nWidth - tChild.GetRect().tSize.nX) / 2;
}

}  // namespace
