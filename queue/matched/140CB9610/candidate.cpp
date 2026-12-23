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
inline D2UIRectStrc GetRectInlined_140CB9610(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct String_140035890;
struct Param2_140069E00
{
    unsigned long long value;
};
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00

struct Label_140CB9610
{
    virtual void Slot0();
    virtual void Load();                               // +0x08
    char _unk0x08[0x78];
    char _unk0x80[0x88];
    char tText[0x28];                                  // +0x108
};

struct Owner_140CB9610 : D2UIWidgetStrc
{
    char _unk0x80[0x558 - 0x80];
    Label_140CB9610 tLabel;                            // +0x558
    char _unk0x688[0x938 - 0x688];
    const char* pText;                                 // +0x938
    unsigned long long nTextLength;                    // +0x940

    void Load();
};

// Gives the label its text and takes over the label's size.
// 0x0000000140CB9610
void Owner_140CB9610::Load()
{
    sub_0000000140069E00(reinterpret_cast<String_140035890*>(tLabel.tText), pText, { nTextLength });
    tLabel.Load();
    const D2UIPointStrc tLabelSize = GetRectInlined_140CB9610(reinterpret_cast<const D2UIWidgetStrc*>(&tLabel)).tSize;
    tRect.tSize.nX = tLabelSize.nX;
    tRect.tSize.nY = tLabelSize.nY;
}
