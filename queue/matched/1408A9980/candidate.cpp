struct Sub_1408A9980
{
    char a[0x38];
};

struct Block16_1408A9980
{
    void* a[2];
};

struct Float2_1408A9980
{
    float x;
    float y;
};

struct Element_1408A9980
{
    void* p00;              // 0x00
    int n08;                // 0x08
    unsigned char n0C;      // 0x0C
    void* p10;              // 0x10
    int n18;                // 0x18
    Block16_1408A9980 t20;  // 0x20
    Sub_1408A9980 tSub;     // 0x30
    Block16_1408A9980 t68;  // 0x68
    Float2_1408A9980 t78;   // 0x78
};

void sub_00000001408A9B80(Sub_1408A9980* pDest, Sub_1408A9980* pSource);   // 0x00000001408A9B80

// Copies the elements of [pFirst, pLast) into the uninitialised storage at pDest; returns the end of the copies.
// 0x00000001408A9980
Element_1408A9980* sub_00000001408A9980(Element_1408A9980* pFirst, Element_1408A9980* pLast, Element_1408A9980* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->p00 = pFirst->p00;
        pDest->n08 = pFirst->n08;
        pDest->n0C = pFirst->n0C;
        pDest->p10 = pFirst->p10;
        pDest->n18 = pFirst->n18;
        pDest->t20 = pFirst->t20;
        sub_00000001408A9B80(&pDest->tSub, &pFirst->tSub);
        pDest->t68 = pFirst->t68;
        pDest->t78 = pFirst->t78;
    }
    return pDest;
}
