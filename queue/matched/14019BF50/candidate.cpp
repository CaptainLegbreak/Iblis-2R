struct Pair_14019BF50
{
    int a;
    int b;
};

struct Rect_14019BF50
{
    int nLeft;
    int nTop;
    int nWidth;
    int nHeight;

    Rect_14019BF50() {}   // non-original: an empty constructor keeps the rect from counting as a /GS buffer
};

struct Panel_14019BF50
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29();
    virtual Rect_14019BF50 GetRect(Pair_14019BF50 tScale, Pair_14019BF50 tCell);   // slot 30 (+0xF0)
};

// Which colour each of the five kinds uses.
extern const unsigned char g_0000000141C813C4[];   // 0x0000000141C813C4
// A colour: blue, green, red and a spare byte.
struct Color_14019BF50
{
    unsigned char nBlue;
    unsigned char nGreen;
    unsigned char nRed;
    unsigned char nSpare;
};
// The colours.
extern const Color_14019BF50 g_0000000141D27238[];   // 0x0000000141D27238

void sub_00000001404B8B60(int nLeft, int nTop, int nRight, int nBottom, unsigned char nBlue, unsigned char nGreen,
                          unsigned char nRed, int nArg8, int nArg9);   // 0x00000001404B8B60

// Draws the box of cell nCell of the panel in the colour of kind nKind (colour 0 for an unknown kind).
// 0x000000014019BF50
void sub_000000014019BF50(Panel_14019BF50* pPanel, int nCell, int nKind)
{
    Pair_14019BF50 tScale = { 1, 1 };
    Pair_14019BF50 tCell = { nCell, 0 };
    Rect_14019BF50 tRect = pPanel->GetRect(tScale, tCell);
    unsigned char nColor = (unsigned int)nKind <= 4 ? g_0000000141C813C4[nKind] : 0;
    int nBottom = tRect.nTop + tRect.nHeight;
    int nRight = tRect.nLeft + tRect.nWidth;
    if (nRight >= tRect.nLeft && nBottom >= tRect.nTop)
    {
        Color_14019BF50 tColor = g_0000000141D27238[nColor];
        sub_00000001404B8B60(tRect.nLeft, tRect.nTop, nRight, nBottom, tColor.nBlue, tColor.nGreen, tColor.nRed, 0, 1);
    }
}
