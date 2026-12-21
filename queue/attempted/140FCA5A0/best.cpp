void sub_0000000140805540(void* pDest, int nValue, int nCount);   // 0x0000000140805540

struct Strided_140FCA5A0
{
    void* pData;                            // 0x00
    int nCount;                             // 0x08
    int nStride;                            // 0x0C
};

// The index part of a mesh section: index count and primitive kind (low two bits).
struct Indices_140FCA5A0
{
    char a00[0x58];
    unsigned int nIndices;                  // 0x58
    char a5C[0x04];
    unsigned int nMode;                     // 0x60
};

struct Section_140FCA5A0
{
    char a00[0x10];
    int nKind;                              // 0x10
    char a14[0x5C];
    Indices_140FCA5A0* pIndices;            // 0x70
};

struct Shape_140FCA5A0
{
    char a00[0x18];
    Section_140FCA5A0* pSection;            // 0x18
};

// Fills the int array with the section's primitive count (strip: n - 2, list: n / 3, else n / 2).
// 0x0000000140FCA5A0
bool sub_0000000140FCA5A0(Shape_140FCA5A0* pThis, Strided_140FCA5A0* pOut)
{
    Section_140FCA5A0* pSection = pThis->pSection;
    if (!pSection || pSection->nKind != 6 || !pOut->pData || !pOut->nCount || pOut->nStride != 4)
        return false;
    Indices_140FCA5A0* pIndices = pSection->pIndices;
    int nPrimitives;
    if (!pIndices)
    {
        nPrimitives = 0;
    }
    else
    {
        switch (pIndices->nMode & 3)
        {
        case 0:
        {
            int n = (int)pIndices->nIndices - 2;
            nPrimitives = n < 0 ? 0 : n;
            break;
        }
        case 1:
            nPrimitives = pIndices->nIndices / 3;
            break;
        default:
            nPrimitives = pIndices->nIndices >> 1;
            break;
        }
    }
    sub_0000000140805540(pOut->pData, nPrimitives, pOut->nCount);
    return true;
}
