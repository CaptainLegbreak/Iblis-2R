struct Vec3_141062680
{
    float x, y, z;
};
extern Vec3_141062680 g_0000000141D38150;   // 0x0000000141D38150

struct Bounds_141062680
{
    Vec3_141062680 tMin;                    // 0x00
    Vec3_141062680 tMax;                    // 0x0C
};

// A span of items: data, count, and one more word.
struct Span_141062680
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int n0C;                       // 0x0C
};

struct Source_141062680;
Span_141062680* sub_0000000141061ED0(Source_141062680* pSource, Span_141062680* pResult);   // 0x0000000141061ED0
// non-original: the second parameter stands for the argument retail's whole-program optimisation dropped (the
// callee never reads rdx); an uninitialised value leaves rdx as it is, as there
void sub_0000000140528700(Vec3_141062680* pMin, int nDropped, Vec3_141062680* pMax);   // 0x0000000140528700
void sub_00000001410D5A20(Span_141062680* pSpan, Bounds_141062680* pBounds);   // 0x00000001410D5A20

struct Owner_141062680
{
    char pad000[0x10];
    char aSource[0x178];                    // 0x10
    Bounds_141062680 tBounds;               // 0x188
};

// Recomputes the bounds of the source's items, or zero bounds when there are none.
// 0x0000000141062680
void sub_0000000141062680(Owner_141062680* pThis)
{
    Span_141062680 tResult;
    Span_141062680 tSpan = *sub_0000000141061ED0((Source_141062680*)pThis->aSource, &tResult);
    if (tSpan.pData && tSpan.nCount)
    {
        int nDropped;
        sub_0000000140528700(&pThis->tBounds.tMin, nDropped, &pThis->tBounds.tMax);
        sub_00000001410D5A20(&tSpan, &pThis->tBounds);
    }
    else
    {
        pThis->tBounds.tMin = g_0000000141D38150;
        pThis->tBounds.tMax = g_0000000141D38150;
    }
}
