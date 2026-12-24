// 0x00000001405FDD00  lay out a panel: place its visible row of cells side by side (one frame width apart) and
// update them, or just update the list; then the second part, then the base panel
struct Point { int x, y; };
struct Size_1405F4570
{
    int nWidth;
    int nHeight;
    Size_1405F4570() : nWidth(0), nHeight(0) {}
    Size_1405F4570(int w, int h) : nWidth(w), nHeight(h) {}
};
struct SpriteHolder_1405F4570
{
    Size_1405F4570 GetFrameSize(int nDirection) const;   // 0x00000001405F4570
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
    SpriteHolder_1405F4570* pSprites;   // 0x88
    int state;                          // 0x90
};
struct Widget_1405F8380;
Point* PositionPhysical_140C87220(Widget_1405F8380* widget, Point* result);   // 0x00000001405F8380
void sub_00000001405FC3A0(Widget*, int, Point*); // 0x00000001405FC3A0

struct TipWidget_140603F60
{
    char pad000[0x580];
    Container tList;                    // 0x580
    char pad[0x718 - 0x580 - sizeof(Container)];
    Widget tFooter;                     // 0x718
    char pad2[0xA70 - 0x718 - sizeof(Widget)];
    bool bRow;                          // 0xA70
    int nRowCount;                      // 0xA74
};
void sub_0000000140603F60(TipWidget_140603F60* pWidget); // 0x0000000140603F60

// 0x00000001405FDD00
void sub_00000001405FDD00(TipWidget_140603F60* pPanel)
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
            tPos.x = (i - nFirst) * nWidth + PositionPhysical_140C87220((Widget_1405F8380*)pList, &tA)->x;
            Point tB;
            tPos.y = PositionPhysical_140C87220((Widget_1405F8380*)pList, &tB)->y;
            sub_00000001405FC3A0(pList, i, &tPos);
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
    sub_0000000140603F60(pPanel);
}
