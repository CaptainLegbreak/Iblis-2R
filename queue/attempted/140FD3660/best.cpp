struct Extent140FD3660
{
    unsigned long long nOffset;
    unsigned int nWidth;
    unsigned int nHeight;
};
struct Region140FD3660
{
    unsigned long long nOffset;
    unsigned int nWidth;
    unsigned int nHeight;
    unsigned int nFlags;
};
struct Desc140FD3660
{
    unsigned int nType;
    Region140FD3660 tRegion;
};
struct Range140FD3660
{
    unsigned long long nBegin;
    unsigned long long nEnd;
};
void sub_0000000140FCC920(void* pTarget, int nZero, void* pArg, int nKind, int nCode, Region140FD3660* pRegion, Range140FD3660* pRange);   // 0x0000000140FCC920

// Submits the extent as a type-0x21 region with code 9.
// 0x0000000140FD3660
void sub_0000000140FD3660(Extent140FD3660* pExtent, void* pTarget, void* pArg)
{
    Desc140FD3660 tDesc;
    tDesc.nType = 0x21;
    tDesc.tRegion.nOffset = pExtent->nOffset;
    tDesc.tRegion.nWidth = pExtent->nWidth;
    tDesc.tRegion.nHeight = pExtent->nHeight;
    tDesc.tRegion.nFlags = 0x20;
    Range140FD3660 tRange = {};
    sub_0000000140FCC920(pTarget, 0, pArg, 4, 9, &tDesc.tRegion, &tRange);
}
