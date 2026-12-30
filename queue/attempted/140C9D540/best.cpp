int sub_0000000140060A40();   // 0x0000000140060A40

// A place on the screen by its corner and size.
struct Box_140C9D540
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};
struct Label_140C9D540
{
    Box_140C9D540 tBox;                     // 0x00
    char a10[0x144 - 0x10];
};
struct Labels_140C9D540
{
    Label_140C9D540* pLabels;               // 0x00
};

inline bool O8(const int& a, const int& na, const int& b, const int& nb, int n) { return a < b + nb - n && a + na >= b + n; }
inline bool OP(const int* a, const int* b, int n) { return a[0] < b[0] + b[2] - n && a[0] + a[2] >= b[0] + n; }

// Moves a box off the first of the placed labels that it overlaps, up or down at first and sideways after more than eight tries; true when none is in its way.
// 0x0000000140C9D540
bool sub_0000000140C9D540(Labels_140C9D540* pLabels, Box_140C9D540* pBox, int nTry, int nMiddle, int nLabels, int nInset, int nGap)
{
    Labels_140C9D540*& pRef = pLabels;
     
    for (int i = 0; i < nLabels; ++i)
    {
        const bool bX = OP(&pBox->nX, &pRef->pLabels[i].tBox.nX, nInset);
        const bool bY = O8(pBox->nY, pBox->nHeight, pRef->pLabels[i].tBox.nY, pRef->pLabels[i].tBox.nHeight, nInset);
        if (bX && bY)
        {
            if (nTry > 8)
            {
                if (pBox->nWidth / 2 != 0 && pBox->nX >= nMiddle)
                    pBox->nX = pRef->pLabels[i].tBox.nX - pBox->nWidth - 1;
                else
                    { const Box_140C9D540& t = pRef->pLabels[i].tBox; pBox->nX = t.nX + 1 + t.nWidth; } 
            }
            else
            {
                int nMove;
                if (pBox->nHeight / 2 != 0 && pBox->nY <= sub_0000000140060A40() - 49)
                    nMove = pRef->pLabels[i].tBox.nY - pBox->nHeight - pBox->nY - nGap;
                else
                {
                    const Box_140C9D540& t = pRef->pLabels[i].tBox;
                    nMove = t.nHeight + t.nY - pBox->nY + nGap;
                }
                pBox->nY += nMove;
            }
            return false;
        }
    }
    return true;
}
