// Clamps the box's position into the rectangle so that it stays inside (using the larger of its two widths and its
// height plus the bottom margin), then updates its right and bottom edges.
struct Rect_1406B4EB0
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

struct Box_1406B4EB0
{
    char unk0x00[0x60];
    int nX;                                 // 0x60
    int nY;                                 // 0x64
    int nWidth;                             // 0x68
    int nHeight;                            // 0x6C
    int nRight;                             // 0x70
    int nBottom;                            // 0x74
    int nMinWidth;                          // 0x78
    int nMarginBottom;                      // 0x7C
};

inline const int& Max_1406B4EB0(const int& a, const int& b) { return b > a ? b : a; }
inline const int& Clamp_1406B4EB0(const int& nValue, const int& nLow, const int& nHigh)
{
    return nValue < nLow ? nLow : (nValue > nHigh ? nHigh : nValue);
}

// 0x00000001406B4EB0
void sub_00000001406B4EB0(Box_1406B4EB0* pBox, const Rect_1406B4EB0* pRect)
{
    int nHighX = pRect->nRight - Max_1406B4EB0(pBox->nMinWidth, pBox->nWidth) + pRect->nLeft;
    pBox->nX = Clamp_1406B4EB0(pBox->nX, pRect->nLeft, nHighX);
    pBox->nRight = pBox->nX;
    int nHighY = pRect->nBottom - pBox->nMarginBottom - pBox->nHeight + pRect->nTop;
    pBox->nY = Clamp_1406B4EB0(pBox->nY, pRect->nTop, nHighY);
    pBox->nBottom = pBox->nHeight + pBox->nY;
}
