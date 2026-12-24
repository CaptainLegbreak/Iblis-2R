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

struct Context_1408F1C60
{
    char aPad000[0xC8];
    unsigned int nVisibleMask;          // 0xC8
    char aPad0CC[0xD0 - 0xCC];
    Matrix_1408A4D90 tClip;             // 0xD0
    char aPad110[0x118 - 0x110];
    char aData118[0x08];                // 0x118
};

struct Bounds_1408F1C60
{
    char aPad00[0x40];
    Vector_1408A4D90 tMin;              // 0x40
    Vector_1408A4D90 tMax;              // 0x50
};

struct Layer_1408F1C60
{
    char aPad00[0x20];
    unsigned int nMask;                 // 0x20
};

struct Item_1408F1C60
{
    Bounds_1408F1C60* pBounds;          // 0x00
    Layer_1408F1C60* pLayer;            // 0x08
    void* pData;                        // 0x10
    int nIndex;                         // 0x18
};

struct Holder_1408F1C60
{
    char aPad00[0x10];
    void* pValue;                       // 0x10
};

struct Visitor_1408F1C60
{
    Context_1408F1C60* pContext;        // 0x00
    void* pUnknown08;                   // 0x08
    Holder_1408F1C60* pHolder;          // 0x10
    void** ppTarget;                    // 0x18
    void* pUser;                        // 0x20
};

// Skips items whose layer is hidden or whose bounds fall outside the clip volume; passes the rest on.
// 0x00000001408F1C60
void sub_00000001408F1C60(Visitor_1408F1C60* pThis, const Item_1408F1C60* pItem)
{
    Layer_1408F1C60* pLayer = pItem->pLayer;
    void* pData = pItem->pData;
    int nIndex = pItem->nIndex;
    if ((pLayer->nMask & pThis->pContext->nVisibleMask) == 0)
        return;
    if (!sub_00000001408A4D90(&pThis->pContext->tClip, pItem->pBounds->tMin, pItem->pBounds->tMax))
        return;
    sub_00000001408697B0(nullptr, pThis->pHolder->pValue, *pThis->ppTarget, nIndex, pData, pLayer, nullptr, pData, pThis->pUser, pThis->pContext->aData118, 1);
}
