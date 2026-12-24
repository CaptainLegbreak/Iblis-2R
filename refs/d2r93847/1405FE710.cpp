// 0x000000014086EEC0  widget button
// D2R-only (widget UI): shows a button's pressed state: marks it (+0x67A), sets the image frame (0x140859700 on the
// image at +0x680) to the pressed frame (+0x7F4) or, when that is unset (negative), the normal frame (+0x7E8), copies
// the matching colour (+0x808 or +0x7F8) and its alpha into the drawn state, and refreshes (0x140870460).

struct D2ColorStrc
{
    float fRed;                                      // +0x00
    float fGreen;                                    // +0x04
    float fBlue;                                     // +0x08
    float fAlpha;                                    // +0x0C
};

struct D2ImageWidgetStrc
{
    char _unk0x00[0x714 - 0x680];

    void SetFrame(int nFrame);   // 0x0000000140859700
};

struct D2ButtonWidgetStrc
{
    char _unk0x000[0x67A];
    bool bPressed;                                   // +0x67A
    char _unk0x67B[0x680 - 0x67B];
    D2ImageWidgetStrc tImage;                        // +0x680
    float fAlpha;                                    // +0x714
    int nUnk718;                                     // +0x718
    D2ColorStrc tColor;                              // +0x71C
    char _unk0x72C[0x7E8 - 0x72C];
    int nFrame;                                      // +0x7E8
    int nUnk7EC;                                     // +0x7EC
    int nUnk7F0;                                     // +0x7F0
    int nPressedFrame;                               // +0x7F4
    D2ColorStrc tNormalColor;                        // +0x7F8
    D2ColorStrc tPressedColor;                       // +0x808

    int GetFrame() const
    {
        return nPressedFrame >= 0 ? nPressedFrame : nFrame;
    }
};

void sub_0000000140870460(D2ButtonWidgetStrc* pButton);   // 0x0000000140870460

// 0x000000014086EEC0
void sub_000000014086EEC0(D2ButtonWidgetStrc* pButton)
{
    pButton->bPressed = true;
    D2ImageWidgetStrc* pImage = &pButton->tImage;
    pImage->SetFrame(pButton->GetFrame());
    pButton->tColor = pButton->nPressedFrame < 0 ? pButton->tNormalColor : pButton->tPressedColor;
    pButton->fAlpha = pButton->nPressedFrame >= 0 ? pButton->tPressedColor.fAlpha : pButton->tNormalColor.fAlpha;
    sub_0000000140870460(pButton);
}
