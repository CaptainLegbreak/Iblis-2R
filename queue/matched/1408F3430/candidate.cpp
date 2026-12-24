#include <xmmintrin.h>

struct Matrix_1408A4D90
{
    __m128 aRows[4];
};

struct __declspec(align(16)) Vector_1408A4D90
{
    float x, y, z, w;
};

// Box test against the clip volume of the matrix (min and max corners).
bool sub_00000001408A4D90(const Matrix_1408A4D90* pMatrix, Vector_1408A4D90 vMin, Vector_1408A4D90 vMax);   // 0x00000001408A4D90

// Arguments 1 and 8 are unused (LTCG drops their setup); what the caller passed there is not known.
void sub_00000001408697B0(void* pUnused0, void* pArg1, void* pArg2, int nArg3, void* pArg4, void* pArg5, void* pArg6, void* pUnused7, void* pArg8, void* pArg9, int nArg10);   // 0x00000001408697B0

struct Context_1408F3430
{
    char aPad000[0xC0];
    struct Clip
    {
        Matrix_1408A4D90 tClip;
        char aPad40[0xC0];
    } aClips[5];                        // 0x0C0
    char aPad5C0[0x600 - 0x5C0];
    unsigned int nVisibleMask;          // 0x600

    __forceinline const Matrix_1408A4D90* GetClip(int nView) const { return &(aClips + nView)->tClip; }
};

struct Bounds_1408F3430
{
    char aPad00[0x40];
    Vector_1408A4D90 tMin;              // 0x40
    Vector_1408A4D90 tMax;              // 0x50
};

struct Layer_1408F3430
{
    char aPad00[0x20];
    unsigned int nMask;                 // 0x20
};

struct Item_1408F3430
{
    Bounds_1408F3430* pBounds;          // 0x00
    Layer_1408F3430* pLayer;            // 0x08
    void* pData;                        // 0x10
    int nIndex;                         // 0x18
};

struct Holder_1408F3430
{
    char aPad00[0x10];
    void* pValue;                       // 0x10
};

struct Visitor_1408F3430
{
    Context_1408F3430* pContext;        // 0x00
    const int* pView;                   // 0x08
    void* pUnknown10;                   // 0x10
    Holder_1408F3430* pHolder;          // 0x18
    void** ppTarget;                    // 0x20
    void* pUser;                        // 0x28
    void** ppViewData;                  // 0x30
};

// Skips items whose layer is hidden or whose bounds fall outside the view's clip volume; passes the rest on.
// 0x00000001408F3430
void sub_00000001408F3430(Visitor_1408F3430* pThis, const Item_1408F3430* pItem)
{
    Layer_1408F3430* pLayer = pItem->pLayer;
    void* pData = pItem->pData;
    int nIndex = pItem->nIndex;
    if ((pLayer->nMask & pThis->pContext->nVisibleMask) == 0)
        return;
    const Matrix_1408A4D90* pClip = pThis->pContext->GetClip(*pThis->pView);
    if (!sub_00000001408A4D90(pClip, pItem->pBounds->tMin, pItem->pBounds->tMax))
        return;
    sub_00000001408697B0(nullptr, pThis->pHolder->pValue, *pThis->ppTarget, nIndex, pData, pLayer, nullptr, pData, pThis->pUser, pThis->ppViewData[*pThis->pView], 1);
}
