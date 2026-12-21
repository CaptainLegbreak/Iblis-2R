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

struct Slider_140D501C0 : D2UIWidgetStrc
{
    char _unk0x80[0xC0 - 0x80];
    float fValue;                                      // +0xC0
    char _unk0xC4[0x16C - 0xC4];
    int nOffset;                                       // +0x16C
    char _unk0x170[0x180 - 0x170];
    void* pTarget;                                     // +0x180

    void Set(float fNewValue, void* pNewTarget);

    // GetRect, as LTCG inlined it here one level deep.
    D2UIRectStrc GetRectInlined() const
    {
        if (bFitToParent)
        {
            const D2UIRectStrc tParentRect = pParent->GetRect();
            return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
        }

        return tRect;
    }
};

// Stores the value and the target, then (with the widget's rectangle getter inlined one level, as LTCG did) sets the offset to the widget's height less the value.
// 0x0000000140D501C0
void Slider_140D501C0::Set(float fNewValue, void* pNewTarget)
{
    fValue = fNewValue;
    pTarget = pNewTarget;
    nOffset = GetRectInlined().tSize.nY - static_cast<int>(fNewValue);
}
