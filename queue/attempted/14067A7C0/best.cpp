struct UI
{
    char pad00[0x30];
    UI* pParent;                            // 0x30
    char pad38[0x48];
    float fScale;                           // 0x80
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The node's own scale times those of its parents.
// 0x0000000140189160
static __declspec(noinline) float sub_0000000140189160(UI* pNode)
{
    return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
}

int sub_00000001400658B0();   // 0x00000001400658B0
int sub_0000000140065940();   // 0x0000000140065940

struct Size_14067A7C0
{
    int nWidth;
    int nHeight;
};
inline Size_14067A7C0 GetScreenSize()
{
    Size_14067A7C0 tSize;
    tSize.nWidth = sub_00000001400658B0();
    tSize.nHeight = sub_0000000140065940();
    return tSize;
}
inline float GetScale()
{
    UI* pNode = g_0000000141EF6910;
    if (pNode)
        return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
    return 1.0f;
}

struct Settings_14067A7C0
{
    char pad000[0xA40];
    int nMargin;                            // 0xA40
};
struct Box_14067A7C0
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
// 0x000000014067A7C0
int sub_000000014067A7C0(const Settings_14067A7C0* pSettings, const Box_14067A7C0* pBox)
{
    int nMargin = (int)((float)pSettings->nMargin * GetScale());
    int nRight = GetScreenSize().nWidth - nMargin;
    int nWidth = pBox->nWidth > pBox->nMinWidth ? pBox->nWidth : pBox->nMinWidth;
    int nLeft = pBox->nLeft;
    if (nLeft < nMargin)
        return nLeft - nMargin;
    if (nWidth + nLeft >= nRight)
        return nWidth - nRight - nMargin + nLeft + nMargin;
    return 0;
}
