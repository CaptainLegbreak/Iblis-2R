// 0x000000014066D640  lay out a panel: place its visible row of cells side by side (one frame width apart) and
// update them, or just update the list; then the second part, then the base panel
struct Point { int x, y; };
struct Size_140663EB0
{
    int nWidth;
    int nHeight;
    Size_140663EB0() : nWidth(0), nHeight(0) {}
    Size_140663EB0(int w, int h) : nWidth(w), nHeight(h) {}
};
struct SpriteHolder_140663EB0
{
    Size_140663EB0 GetFrameSize(int nDirection) const;   // 0x0000000140663EB0
};

struct Widget
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void update();
    unsigned char pad[73];
    bool visible;
    Widget** begin;
    unsigned long long count;
};
struct Container : Widget
{
    unsigned char gap[32];
    SpriteHolder_140663EB0* pSprites;   // 0x88
    int state;                          // 0x90
};
struct Widget_140667CC0;
Point* PositionPhysical_140D096B0(Widget_140667CC0* widget, Point* result);   // 0x0000000140667CC0
void sub_000000014066BCE0(Widget*, int, Point*); // 0x000000014066BCE0

struct TipWidget_140673810
{
    char pad000[0x580];
    Container tList;                    // 0x580
    char pad[0x718 - 0x580 - sizeof(Container)];
    Widget tFooter;                     // 0x718
    char pad2[0xA70 - 0x718 - sizeof(Widget)];
    bool bRow;                          // 0xA70
    int nRowCount;                      // 0xA74
};
void sub_0000000140673810(TipWidget_140673810* pWidget); // 0x0000000140673810

// 0x000000014066D640
void sub_000000014066D640(TipWidget_140673810* pPanel)
{
    Container* pList = &pPanel->tList;
    if (pPanel->bRow)
    {
        int nFirst = pList->state;
        int nEnd = nFirst + pPanel->nRowCount;
        for (int i = nFirst; i < nEnd; ++i)
        {
            int nWidth = pList->pSprites->GetFrameSize(0).nWidth;
            Point tA;
            Point tPos;
            tPos.x = (i - nFirst) * nWidth + PositionPhysical_140D096B0((Widget_140667CC0*)pList, &tA)->x;
            Point tB;
            tPos.y = PositionPhysical_140D096B0((Widget_140667CC0*)pList, &tB)->y;
            sub_000000014066BCE0(pList, i, &tPos);
        }
        if (pList->visible)
        {
            Widget** end = pList->begin + pList->count;
            for (Widget** it = pList->begin; it != end; ++it)
            {
                if ((*it)->visible)
                    (*it)->update();
            }
        }
    }
    else
        pList->update();
    pPanel->tFooter.update();
    sub_0000000140673810(pPanel);
}
