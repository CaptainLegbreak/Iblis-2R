// Sets the visible range if it fits inside the source, and mirrors it to the attached view; 37 when it does not fit.
struct Source_0000000140DE7E50
{
    char unk0x00[0x3C];
    unsigned int nLength;   // 0x3C
};

struct Range_0000000140DE7E50
{
    char unk0x00[0x1C];
    unsigned int nStart;   // 0x1C
    unsigned int nCount;   // 0x20
};

struct View_0000000140DE7E50
{
    char unk0x000[0x248];
    Range_0000000140DE7E50* pRange;   // 0x248
};

struct Control_0000000140DE7E50
{
    char unk0x000[0x38];
    Source_0000000140DE7E50* pSource;   // 0x38
    char unk0x040[0x20];
    unsigned int nStart;   // 0x60
    unsigned int nCount;   // 0x64
    char unk0x068[0x450];
    View_0000000140DE7E50* pView;   // 0x4B8
};

// 0x0000000140DE7E50
int sub_0000000140DE7E50(Control_0000000140DE7E50* pThis, unsigned int nStart, unsigned int nCount)
{
    if (!pThis->pSource || nStart >= pThis->pSource->nLength || nStart + nCount > pThis->pSource->nLength)
    {
        return 0x25;
    }
    pThis->nStart = nStart;
    pThis->nCount = nCount;
    if (pThis->pView)
    {
        pThis->pView->pRange->nStart = nStart;
        pThis->pView->pRange->nCount = pThis->nCount;
    }
    return 0;
}
