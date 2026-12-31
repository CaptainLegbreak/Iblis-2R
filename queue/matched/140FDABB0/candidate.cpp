#include <emmintrin.h>
extern "C" int abs(int);
#pragma intrinsic(abs)
struct sub_0000000140F7F840_Row
{
    int nValue;                             // 0x00
    int nUnused04;                          // 0x04
    int nUnused08;                          // 0x08
};
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830

struct alignas(16) Vec4_140FDABB0
{
    float x, y, z, w;

    Vec4_140FDABB0();   // 0x00000001402DCFB0
};
struct Matrix_140FDABB0
{
    Vec4_140FDABB0 r[4];                    // 0x00
};
struct Rows_140FDABB0
{
    struct Row { float x, y, z, w; } r[4];  // 0x00
};
struct Points_140FDBB60
{
    float* pData;                           // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline bool IsEmpty() const { return !pData || !nCount; }
};
struct Context_140FDBB60
{
    unsigned int nFlags;                    // 0x00
    int nPrimitive;                         // 0x04
    char a08[0x60];
    Points_140FDBB60 tPositions;            // 0x68
    Points_140FDBB60 tNormals;              // 0x78
    void* pRandom;                          // 0x88
};

struct Shape_140FDABB0;
bool sub_0000000140FDBB60(Context_140FDBB60* pContext, const Points_140FDBB60* pPoints);   // 0x0000000140FDBB60
bool sub_0000000140FDBD50(Shape_140FDABB0* pShape, const Matrix_140FDABB0* pPlace, Context_140FDBB60* pContext, const Points_140FDBB60* pPoints);   // 0x0000000140FDBD50
typedef Rows_140FDABB0::Row Row_140FDABB0;

// Makes the points of a cone: first their directions, where they are asked for, then the points in the current coordinate frame.
// 0x0000000140FDABB0
bool sub_0000000140FDABB0(Shape_140FDABB0* pShape, const Rows_140FDABB0* pPlace, Context_140FDBB60* pContext)
{
    Points_140FDBB60 tPoints = pContext->tPositions;
    if (!pContext->tNormals.IsEmpty())
    {
        if (!sub_0000000140FDBB60(pContext, &pContext->tNormals))
            return false;
        if (tPoints.IsEmpty())
        {
            tPoints.pData = pContext->tNormals.pData;
            tPoints.nCount = pContext->tNormals.nCount;
            tPoints.nStride = pContext->tNormals.nStride;
        }
    }
    // The rows that hold the current coordinate frame's axes.
    int aAxes[3];
    for (int i = 0; i < 3; ++i)
        aAxes[i] = (&g_0000000141C37830[g_0000000141E75CBC].nValue)[i];
    int aSizes[3];
    for (int i = 0; i < 3; ++i)
        aSizes[i] = abs(aAxes[i]);
    unsigned int aRows[3];
    for (int i = 0; i < 3; ++i)
        aRows[i] = aSizes[i] - 1;
    Matrix_140FDABB0 tPlace;
    _mm_store_ps(&tPlace.r[0].x, _mm_load_ps(&pPlace->r[aRows[0]].x));
    (Row_140FDABB0&)tPlace.r[1] = pPlace->r[aRows[1]];
    (Row_140FDABB0&)tPlace.r[2] = pPlace->r[aRows[2]];
    (Row_140FDABB0&)tPlace.r[3] = pPlace->r[3];
    bool bMade = true;
    if (pContext->nPrimitive != 0)
        bMade = sub_0000000140FDBD50(pShape, &tPlace, pContext, &tPoints);
    return bMade;
}
