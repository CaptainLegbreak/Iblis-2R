struct Pair_1401DE7F0
{
    int a;
    int b;
};

struct Rect_1401DE7F0
{
    int nLeft;
    int nTop;
    int nWidth;
    int nHeight;

    Rect_1401DE7F0() {}   // non-original: an empty constructor keeps the rect from counting as a /GS buffer
};

struct Panel_1401DE7F0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29();
    virtual Rect_1401DE7F0 GetRect(Pair_1401DE7F0 tScale, Pair_1401DE7F0 tCell);   // slot 30 (+0xF0)
};

// Which colour each of the five kinds uses.
extern const unsigned char g_0000000141D705D0[];   // 0x0000000141D705D0
// A colour: blue, green, red and a spare byte.
struct Color_1401DE7F0
{
    unsigned char nBlue;
    unsigned char nGreen;
    unsigned char nRed;
    unsigned char nSpare;
};
// The colours.
extern const Color_1401DE7F0 g_0000000141E164B8[];   // 0x0000000141E164B8

void sub_0000000140527430(int nLeft, int nTop, int nRight, int nBottom, unsigned char nBlue, unsigned char nGreen,
                          unsigned char nRed, int nArg8, int nArg9);   // 0x0000000140527430

// Draws the box of cell nCell of the panel in the colour of kind nKind (colour 0 for an unknown kind).
// 0x00000001401DE7F0
void sub_00000001401DE7F0(Panel_1401DE7F0* pPanel, int nCell, int nKind)
{
    Pair_1401DE7F0 tScale = { 1, 1 };
    Pair_1401DE7F0 tCell = { nCell, 0 };
    Rect_1401DE7F0 tRect = pPanel->GetRect(tScale, tCell);
    unsigned char nColor = (unsigned int)nKind <= 4 ? g_0000000141D705D0[nKind] : 0;
    int nBottom = tRect.nTop + tRect.nHeight;
    int nRight = tRect.nLeft + tRect.nWidth;
    if (nRight >= tRect.nLeft && nBottom >= tRect.nTop)
    {
        Color_1401DE7F0 tColor = g_0000000141E164B8[nColor];
        sub_0000000140527430(tRect.nLeft, tRect.nTop, nRight, nBottom, tColor.nBlue, tColor.nGreen, tColor.nRed, 0, 1);
    }
}
