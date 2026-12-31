struct UI
{
    char pad00[0x30];
    UI* pParent;                            // 0x30
    char pad38[0x48];
    float fScale;                           // 0x80
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The node's own scale times those of its parents.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(UI* pNode)
{
    return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
}

int sub_00000001400609B0();   // 0x00000001400609B0
int sub_0000000140060A40();   // 0x0000000140060A40

struct Size_14060AE20
{
    int nWidth;
    int nHeight;
};
inline Size_14060AE20 GetScreenSize()
{
    for (int nOnce = 1; nOnce; --nOnce) {}   // non-original
    Size_14060AE20 tSize;
    tSize.nWidth = sub_00000001400609B0();
    tSize.nHeight = sub_0000000140060A40();
    return tSize;
}
inline float GetScale()
{
    UI* pNode = g_0000000141E076A8;
    if (pNode)
        return (pNode->pParent ? sub_0000000140154A50(pNode->pParent) : 1.0f) * pNode->fScale;
    return 1.0f;
}

struct Settings_14060AE20
{
    char pad000[0xA40];
    int nMargin;                            // 0xA40
};
struct Box_14060AE20
{
    char pad00[0x60];
    int nLeft;                              // 0x60
    int nTop;                               // 0x64
    int nWidth;                             // 0x68
    int nHeight;                            // 0x6C
    char pad70[8];
    int nMinWidth;                          // 0x78
};

// How far the box sticks out of the screen's scaled side margins: negative on the left, positive on the right.
// 0x000000014060AE20
int sub_000000014060AE20(const Settings_14060AE20* pSettings, const Box_14060AE20* pBox)
{
    const float fMargin = (float)pSettings->nMargin * GetScale();
    const int nMargin = (int)fMargin;
    const int nRight = GetScreenSize().nWidth - (int)fMargin;
    const int& nEdge = nRight;
    const int nLeft = pBox->nLeft;
    const int nMin = pBox->nMinWidth;
    const int nWidth = pBox->nWidth <= nMin ? nMin : pBox->nWidth;
    if (nLeft < nMargin)
        return nLeft - nMargin;
    if (nWidth + nLeft >= nEdge)
        return nWidth - nRight - (int)fMargin + nLeft + nMargin;
    return 0;
}
