// iblis: std:c++17
#include <algorithm>
struct Point_14067ABB0 { int x, y; };
struct Panel_14067ABB0
{
    char unk0x00[0x50];
    Point_14067ABB0 tScroll;   // 0x50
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
struct Scaler_14067ABB0 { char unk0x00[0x30]; void* pSource; char unk0x38[0x48]; float fScale; };
struct Window_14067ABB0
{
    char unk0x00[0x168];
    Panel_14067ABB0* pPanel;   // 0x168
    unsigned long long nCount; // 0x170
    char unk0x178[0xA40 - 0x178];
    int nMargin;               // 0xA40
};
extern Scaler_14067ABB0* g_0000000141EF6910;   // 0x0000000141EF6910
void sub_00000001406B4830(Panel_14067ABB0*);          // 0x00000001406B4830
float sub_0000000140189160(void*);                    // 0x0000000140189160
int sub_00000001400658B0();                           // 0x00000001400658B0
int sub_0000000140065940();                           // 0x0000000140065940
void sub_000000014067AB10(Window_14067ABB0*);         // 0x000000014067AB10

inline float GetScale()
{
    Scaler_14067ABB0* p = g_0000000141EF6910;
    if (!p)
        return 1.0f;
    return (p->pSource ? sub_0000000140189160(p->pSource) : 1.0f) * p->fScale;
}

// Scrolls the panel by nDelta and keeps it inside the screen, a scaled margin from each edge.
// 0x000000014067ABB0
void sub_000000014067ABB0(Window_14067ABB0* pThis, int nDelta)
{
    if (!pThis->nCount || !nDelta)
        return;
    Panel_14067ABB0* pPanel = pThis->pPanel;
    pPanel->tScroll = Point_14067ABB0{ pPanel->tScroll.x - nDelta, pPanel->tScroll.y };
    sub_00000001406B4830(pPanel);
    int nMargin = (int)((float)pThis->nMargin * GetScale());
    int nHeight = sub_00000001400658B0();
    int nWidth = sub_0000000140065940();
    int nMaxX = nHeight - std::max(pPanel->nHeight, pPanel->nMinHeight) - nMargin;
    pPanel->nX = std::clamp(pPanel->nX, nMargin, nMaxX);
    pPanel->nLeft = pPanel->nX;
    int nMaxY = nWidth - 2 * nMargin - pPanel->nBorder - pPanel->nWidth + nMargin;
    pPanel->nY = std::clamp(pPanel->nY, nMargin, nMaxY);
    pPanel->nRight = pPanel->nWidth + pPanel->nY;
    sub_000000014067AB10(pThis);
}
