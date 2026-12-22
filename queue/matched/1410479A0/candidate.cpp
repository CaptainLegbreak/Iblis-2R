struct Span_141047340
{
    void* pData;
    unsigned int nCount;    // +0x08
};

struct Vector_141047340
{
    Vector_141047340() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
    void* pFirst;
    void* pLast;
    void* pEnd;
};

struct Scratch_141047340
{
    Scratch_141047340() : pBuffer(nullptr) {}
    void* pBuffer;              // +0x00
    void* pUnused;              // +0x08
    Vector_141047340 tItems;    // +0x10
    char aSpare[0x10];          // +0x28
};

struct Image_141047340
{
    virtual void Slot0();
    virtual int GetKind();
    char pad08[0x18];
    unsigned int nLevels;   // +0x20
    char pad24[0xC];
    unsigned int nWidth;    // +0x30
    char pad34[0xC];
    unsigned int nHeight;   // +0x40
};

void sub_000000014104E140(Image_141047340* pImage, Scratch_141047340* pScratch);   // 0x000000014104E140
void sub_000000014104AE00(Scratch_141047340* pScratch, Span_141047340* pDest, Span_141047340* pFirst, Span_141047340* pSecond);   // 0x000000014104AE00

// 0x00000001410479A0
bool sub_00000001410479A0(Image_141047340* pImage, Span_141047340* pFirst, Span_141047340* pSecond, Span_141047340* pDest)
{
    if (pImage->nLevels < 2 || pFirst->nCount != pDest->nCount || pFirst->nCount == 0 || pSecond->nCount != pDest->nCount || pSecond->nCount == 0 || pImage->GetKind() != 2)
        return false;
    unsigned int nHalfWidth = pImage->nWidth >> 1;
    unsigned int nHalfHeight = pImage->nHeight >> 1;
    if (pImage->nLevels != nHalfWidth)
        return false;
    nHalfWidth *= 2;
    if (nHalfHeight && nHalfHeight != nHalfWidth)
        return false;
    if (nHalfWidth != pImage->nWidth || nHalfHeight * 2 != pImage->nHeight)
        return false;
    Scratch_141047340 tScratch;
    sub_000000014104E140(pImage, &tScratch);
    sub_000000014104AE00(&tScratch, pDest, pFirst, pSecond);
    return true;
}
