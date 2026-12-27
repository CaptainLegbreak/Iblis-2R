int sub_0000000140060A40();   // 0x0000000140060A40
struct Rect_140CA0390
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};
struct Entry_140CA0390
{
    Rect_140CA0390 tRect;                          // 0x000
    int nId;                                // 0x010
    char pad014[0x148 - 0x14];
};
struct Entries_140CA0390
{
    Entry_140CA0390* pData;                        // 0x00
    unsigned long long nCount;              // 0x08
};
inline bool Overlap_140CA0390(const Rect_140CA0390& a, const Rect_140CA0390& b)
{
    const int nLeft = a.nX >= b.nX ? a.nX : b.nX;
    const int nRight = b.nX + b.nWidth < a.nX + a.nWidth ? b.nX + b.nWidth : a.nX + a.nWidth;
    if (nRight - nLeft <= 0)
        return false;
    const int nTop = a.nY >= b.nY ? a.nY : b.nY;
    const int nBottom = b.nY + b.nHeight < a.nY + a.nHeight ? b.nY + b.nHeight : a.nY + a.nHeight;
    return nBottom - nTop > 0;
}

// Keeps a new label on the screen, and moves it above the labels it would cover.
// 0x0000000140CA0390
bool sub_0000000140CA0390(const Entries_140CA0390* pEntries, Rect_140CA0390* pRect, int nScreen, int nLeft)
{
    const int nBottom = sub_0000000140060A40() - 0x31;
    if (pRect->nX < nLeft)
    {
        pRect->nX = 6;
        pRect->nWidth += nLeft - 6;
    }
    if (pRect->nY < 6)
        pRect->nY = 6;
    if (pRect->nX + pRect->nWidth >= nScreen)
        pRect->nX = nScreen - pRect->nWidth - 1;
    if (pRect->nHeight + pRect->nY >= nBottom)
        pRect->nY = nBottom - pRect->nHeight;
    for (int i = 0; i < pEntries->nCount; ++i)
    {
        bool bMoved = false;
        for (int j = 0; j < pEntries->nCount; ++j)
        {
            const Entry_140CA0390& tEntry = pEntries->pData[j];
            if (tEntry.nId != -1 && Overlap_140CA0390(*pRect, tEntry.tRect))
            {
                pRect->nY = tEntry.tRect.nY - pRect->nHeight - 1;
                bMoved = true;
            }
        }
        if (!bMoved)
            break;
    }
    return true;
}
