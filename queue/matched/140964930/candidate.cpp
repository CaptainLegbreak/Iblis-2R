#include <xmmintrin.h>

struct Matrix_1409163B0
{
    __m128 aRows[4];
};

struct __declspec(align(16)) Vector_1409163B0
{
    float x, y, z, w;
};

// Box test against the clip volume of the matrix (min and max corners).
bool sub_00000001409163B0(const Matrix_1409163B0* pMatrix, Vector_1409163B0 vMin, Vector_1409163B0 vMax);   // 0x00000001409163B0

// Arguments 1 and 8 are unused (LTCG drops their setup); what the caller passed there is not known.
void sub_00000001408DACB0(void* pUnused0, void* pArg1, void* pArg2, int nArg3, void* pArg4, void* pArg5, void* pArg6, void* pUnused7, void* pArg8, void* pArg9, int nArg10);   // 0x00000001408DACB0

struct Context_140964930
{
    char aPad000[0xC8];
    unsigned int nVisibleMask;          // 0xC8
    char aPad0CC[0xD0 - 0xCC];
    Matrix_1409163B0 tClip;             // 0xD0
    char aPad110[0x118 - 0x110];
    char aData118[0x08];                // 0x118
};

struct Bounds_140964930
{
    char aPad00[0x40];
    Vector_1409163B0 tMin;              // 0x40
    Vector_1409163B0 tMax;              // 0x50
};

struct Layer_140964930
{
    char aPad00[0x20];
    unsigned int nMask;                 // 0x20
};

struct Item_140964930
{
    Bounds_140964930* pBounds;          // 0x00
    Layer_140964930* pLayer;            // 0x08
    void* pData;                        // 0x10
    int nIndex;                         // 0x18
};

struct Holder_140964930
{
    char aPad00[0x10];
    void* pValue;                       // 0x10
};

struct Visitor_140964930
{
    Context_140964930* pContext;        // 0x00
    void* pUnknown08;                   // 0x08
    Holder_140964930* pHolder;          // 0x10
    void** ppTarget;                    // 0x18
    void* pUser;                        // 0x20
};

// Skips items whose layer is hidden or whose bounds fall outside the clip volume; passes the rest on.
// 0x0000000140964930
void sub_0000000140964930(Visitor_140964930* pThis, const Item_140964930* pItem)
{
    Layer_140964930* pLayer = pItem->pLayer;
    void* pData = pItem->pData;
    int nIndex = pItem->nIndex;
    if ((pLayer->nMask & pThis->pContext->nVisibleMask) == 0)
        return;
    if (!sub_00000001409163B0(&pThis->pContext->tClip, pItem->pBounds->tMin, pItem->pBounds->tMax))
        return;
    sub_00000001408DACB0(nullptr, pThis->pHolder->pValue, *pThis->ppTarget, nIndex, pData, pLayer, nullptr, pData, pThis->pUser, pThis->pContext->aData118, 1);
}
