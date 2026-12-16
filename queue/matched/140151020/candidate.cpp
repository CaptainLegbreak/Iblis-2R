struct Rect_140151020
{
    int nLeft;      // 0x00
    int nTop;       // 0x04
    int nRight;     // 0x08
    int nBottom;    // 0x0C
};

struct Layout_140151020
{
    unsigned nFlags;            // 0x00
    Rect_140151020 tArea;       // 0x04
    Rect_140151020 tMargins;    // 0x14
};

extern Layout_140151020* g_0000000141D68290;   // 0x0000000141D68290
extern int g_000000014198C308;   // 0x000000014198C308
extern int g_000000014198C3C4;   // 0x000000014198C3C4
extern int g_000000014198C3C0;   // 0x000000014198C3C0
extern int g_000000014198C304;   // 0x000000014198C304
extern int g_0000000141A88E04;   // 0x0000000141A88E04
extern int g_0000000141A88E00;   // 0x0000000141A88E00

// Sets the layout's area and margins and marks it changed.
// 0x0000000140151020
void sub_0000000140151020(int nUnused, int nLeft, int nUnused2, int nRight)
{
    Layout_140151020* pLayout = g_0000000141D68290;
    if (!pLayout)
        return;
    Rect_140151020 tArea;
    tArea.nLeft = nLeft;
    tArea.nTop = 0;
    tArea.nRight = nRight;
    tArea.nBottom = g_000000014198C308;
    int nWidth = g_000000014198C3C0;
    int nHeight = g_000000014198C3C4;
    pLayout->tArea = tArea;
    int nExtra = g_0000000141A88E04 ? g_0000000141A88E00 : 0;
    Rect_140151020 tMargins;
    tMargins.nLeft = -0x50;
    tMargins.nTop = -0x50;
    tMargins.nRight = nWidth + 0x50;
    tMargins.nBottom = nHeight - g_000000014198C304;
    pLayout->tMargins = tMargins;
    if (nExtra)
    {
        pLayout->tMargins.nTop -= 0x1E;
        pLayout->tMargins.nLeft -= 0x2D;
        pLayout->tMargins.nRight += 0x1E;
    }
    pLayout->nFlags |= 1;
}
