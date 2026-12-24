struct Vec3_140FDE3B0
{
    float x, y, z;
};
extern Vec3_140FDE3B0 g_0000000141C48F70;   // 0x0000000141C48F70

struct Bounds_140FDE3B0
{
    Vec3_140FDE3B0 tMin;                    // 0x00
    Vec3_140FDE3B0 tMax;                    // 0x0C
};

// A span of items: data, count, and one more word.
struct Span_140FDE3B0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int n0C;                       // 0x0C
};

struct Source_140FDE3B0;
Span_140FDE3B0* sub_0000000140FDDC00(Source_140FDE3B0* pSource, Span_140FDE3B0* pResult);   // 0x0000000140FDDC00
// non-original: the second parameter stands for the argument retail's whole-program optimisation dropped (the
// callee never reads rdx); an uninitialised value leaves rdx as it is, as there
void sub_00000001404B9E20(Vec3_140FDE3B0* pMin, int nDropped, Vec3_140FDE3B0* pMax);   // 0x00000001404B9E20
void sub_0000000141051750(Span_140FDE3B0* pSpan, Bounds_140FDE3B0* pBounds);   // 0x0000000141051750

struct Owner_140FDE3B0
{
    char pad000[0x10];
    char aSource[0x178];                    // 0x10
    Bounds_140FDE3B0 tBounds;               // 0x188
};

// Recomputes the bounds of the source's items, or zero bounds when there are none.
// 0x0000000140FDE3B0
void sub_0000000140FDE3B0(Owner_140FDE3B0* pThis)
{
    Span_140FDE3B0 tResult;
    Span_140FDE3B0 tSpan = *sub_0000000140FDDC00((Source_140FDE3B0*)pThis->aSource, &tResult);
    if (tSpan.pData && tSpan.nCount)
    {
        int nDropped;
        sub_00000001404B9E20(&pThis->tBounds.tMin, nDropped, &pThis->tBounds.tMax);
        sub_0000000141051750(&tSpan, &pThis->tBounds);
    }
    else
    {
        pThis->tBounds.tMin = g_0000000141C48F70;
        pThis->tBounds.tMax = g_0000000141C48F70;
    }
}
