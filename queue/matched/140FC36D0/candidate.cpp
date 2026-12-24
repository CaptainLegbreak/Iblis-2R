struct Span_140FC3070
{
    void* pData;
    unsigned int nCount;    // +0x08
};

struct Vector_140FC3070
{
    Vector_140FC3070() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
    void* pFirst;
    void* pLast;
    void* pEnd;
};

struct Scratch_140FC3070
{
    Scratch_140FC3070() : pBuffer(nullptr) {}
    void* pBuffer;              // +0x00
    void* pUnused;              // +0x08
    Vector_140FC3070 tItems;    // +0x10
    char aSpare[0x10];          // +0x28
};

struct Image_140FC3070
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

void sub_0000000140FC9E70(Image_140FC3070* pImage, Scratch_140FC3070* pScratch);   // 0x0000000140FC9E70
void sub_0000000140FC6B30(Scratch_140FC3070* pScratch, Span_140FC3070* pDest, Span_140FC3070* pFirst, Span_140FC3070* pSecond);   // 0x0000000140FC6B30

// 0x0000000140FC36D0
bool sub_0000000140FC36D0(Image_140FC3070* pImage, Span_140FC3070* pFirst, Span_140FC3070* pSecond, Span_140FC3070* pDest)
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
    Scratch_140FC3070 tScratch;
    sub_0000000140FC9E70(pImage, &tScratch);
    sub_0000000140FC6B30(&tScratch, pDest, pFirst, pSecond);
    return true;
}
