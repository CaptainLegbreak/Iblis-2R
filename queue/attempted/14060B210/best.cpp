// iblis: std:c++17
#include <algorithm>
struct Point_14060B210 { int x, y; };
struct Panel_14060B210
{
    char unk0x00[0x50];
    Point_14060B210 tScroll;   // 0x50
    char unk0x58[0x8];
    int nX;                    // 0x60
    int nY;                    // 0x64
    int nMinHeight;            // 0x68
    int nWidth;                // 0x6C
    int nLeft;                 // 0x70
    int nRight;                // 0x74
    int nHeight;               // 0x78
    int nBorder;               // 0x7C
};
struct Scaler_14060B210 { char unk0x00[0x30]; void* pSource; char unk0x38[0x48]; float fScale; };
struct Window_14060B210
{
    char unk0x00[0x168];
    Panel_14060B210* pPanel;   // 0x168
    unsigned long long nCount; // 0x170
    char unk0x178[0xA40 - 0x178];
    int nMargin;               // 0xA40
};
extern Scaler_14060B210* g_0000000141E076A8;   // 0x0000000141E076A8
void sub_0000000140645040(Panel_14060B210*);          // 0x0000000140645040
float sub_0000000140154A50(void*);                    // 0x0000000140154A50
int sub_00000001400609B0();                           // 0x00000001400609B0
int sub_0000000140060A40();                           // 0x0000000140060A40
void sub_000000014060B170(Window_14060B210*);         // 0x000000014060B170

inline float GetScale()
{
    Scaler_14060B210* p = g_0000000141E076A8;
    if (!p)
        return 1.0f;
    return (p->pSource ? sub_0000000140154A50(p->pSource) : 1.0f) * p->fScale;
}

// Scrolls the panel by nDelta and keeps it inside the screen, a scaled margin from each edge.
// 0x000000014060B210
void sub_000000014060B210(Window_14060B210* pThis, int nDelta)
{
    if (!pThis->nCount || !nDelta)
        return;
    Panel_14060B210* pPanel = pThis->pPanel;
    pPanel->tScroll = Point_14060B210{ pPanel->tScroll.x - nDelta, pPanel->tScroll.y };
    sub_0000000140645040(pPanel);
    int nMargin = (int)((float)pThis->nMargin * GetScale());
    int nHeight = sub_00000001400609B0();
    int nWidth = sub_0000000140060A40();
    int nMaxX = nHeight - std::max(pPanel->nHeight, pPanel->nMinHeight) - nMargin;
    pPanel->nX = std::clamp(pPanel->nX, nMargin, nMaxX);
    pPanel->nLeft = pPanel->nX;
    int nMaxY = nWidth - 2 * nMargin - pPanel->nBorder - pPanel->nWidth + nMargin;
    pPanel->nY = std::clamp(pPanel->nY, nMargin, nMaxY);
    pPanel->nRight = pPanel->nWidth + pPanel->nY;
    sub_000000014060B170(pThis);
}
