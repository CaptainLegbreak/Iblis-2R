struct Sub_14091AF90
{
    char a[0x38];
};

struct Block16_14091AF90
{
    void* a[2];
};

struct Float2_14091AF90
{
    float x;
    float y;
};

struct Element_14091AF90
{
    void* p00;              // 0x00
    int n08;                // 0x08
    unsigned char n0C;      // 0x0C
    void* p10;              // 0x10
    int n18;                // 0x18
    Block16_14091AF90 t20;  // 0x20
    Sub_14091AF90 tSub;     // 0x30
    Block16_14091AF90 t68;  // 0x68
    Float2_14091AF90 t78;   // 0x78
};

void sub_000000014091B190(Sub_14091AF90* pDest, Sub_14091AF90* pSource);   // 0x000000014091B190

// Copies the elements of [pFirst, pLast) into the uninitialised storage at pDest; returns the end of the copies.
// 0x000000014091AF90
Element_14091AF90* sub_000000014091AF90(Element_14091AF90* pFirst, Element_14091AF90* pLast, Element_14091AF90* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
    {
        pDest->p00 = pFirst->p00;
        pDest->n08 = pFirst->n08;
        pDest->n0C = pFirst->n0C;
        pDest->p10 = pFirst->p10;
        pDest->n18 = pFirst->n18;
        pDest->t20 = pFirst->t20;
        sub_000000014091B190(&pDest->tSub, &pFirst->tSub);
        pDest->t68 = pFirst->t68;
        pDest->t78 = pFirst->t78;
    }
    return pDest;
}
