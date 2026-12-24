#include <new>

extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Array_140775090
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090

struct Index_1408CFDE0
{
    int nIndex;
};
struct Array_1408CFDE0;
struct Ref_1408CFDE0;
Index_1408CFDE0* sub_00000001408CFDE0(Array_1408CFDE0* pArray, Index_1408CFDE0* pIndex, const Ref_1408CFDE0* pRef);   // 0x00000001408CFDE0

#include <xmmintrin.h>
struct Vector3_1408C6970
{
    float a[3];

    Vector3_1408C6970(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    Vector3_1408C6970(const Vector3_1408C6970& t) { for (int i = 0; i < 3; ++i) a[i] = t.a[i]; }
};
inline float MinOf(const float& a, const float& b) { return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a), _mm_set_ss(b))); }
inline float MaxOf(const float& a, const float& b) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&a), _mm_set_ss(b))); }

inline Vector3_1408C6970 Min_1408C6970(const Vector3_1408C6970& a, const Vector3_1408C6970& b)
{
    float r[3];
    for (int i = 0; i < 3; ++i)
        r[i] = MinOf(a.a[i], b.a[i]);
    return Vector3_1408C6970(r[0], r[1], r[2]);
}
inline Vector3_1408C6970 Max_1408C6970(const Vector3_1408C6970& a, const Vector3_1408C6970& b)
{
    float r[3];
    for (int i = 0; i < 3; ++i)
        r[i] = MaxOf(a.a[i], b.a[i]);
    return Vector3_1408C6970(r[0], r[1], r[2]);
}

struct Bounds_1408C6970
{
    char unk0x00[0x08];
    Vector3_1408C6970 vMin;                 // 0x08
    Vector3_1408C6970 vMax;                 // 0x14
};

struct Item_1408C6970
{
    char unk0x00[0x04];
    int nCount;                             // 0x04
    Bounds_1408C6970* pBounds;              // 0x08
};

// A growable pointer array: grown by half plus 8 when full.
struct ItemArray_1408C6970
{
    Item_1408C6970** pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline int Add(Item_1408C6970* pItem)
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewSize = nIndex + 1;
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return g_0000000141C48F60;
            }
            if (!sub_0000000140775090((Array_140775090*)this, nGrow))
                return g_0000000141C48F60;
        }
        nSize = nIndex + 1;
        Item_1408C6970** pSlot = &pData[nIndex];
        if (pSlot)
            *pSlot = pItem;
        return nIndex;
    }
};

struct Batch_1408C6970
{
    char unk0x000[0x530];
    ItemArray_1408C6970 tItems;             // 0x530
    char tRefs[0x10];                       // 0x540  Array_1408CFDE0
    char unk0x550[0x5D4 - 0x550];
    int nTotal;                             // 0x5D4
    Vector3_1408C6970 vMin;                 // 0x5D8
    Vector3_1408C6970 vMax;                 // 0x5E4
    unsigned int nLimit;                    // 0x5F0  -1 for no limit
};

// Adds an item (and its reference) unless the batch is full, then grows the batch's count and bounds by it.
// 0x00000001408C6970
bool sub_00000001408C6970(Batch_1408C6970* pThis, Item_1408C6970* pItem, const Ref_1408CFDE0* pRef)
{
    if (pThis->nLimit != (unsigned int)-1 && pThis->tItems.nSize >= pThis->nLimit)
        return false;
    Index_1408CFDE0 tIndex;
    if (sub_00000001408CFDE0((Array_1408CFDE0*)pThis->tRefs, &tIndex, pRef)->nIndex == g_0000000141C48F60)
        return false;
    if (pThis->tItems.Add(pItem) == g_0000000141C48F60)
        return false;
    pThis->nTotal += pItem->nCount;
    Bounds_1408C6970* pBounds = pItem->pBounds;
    pThis->vMin = Min_1408C6970(pThis->vMin, pBounds->vMin);
    pThis->vMax = Max_1408C6970(pThis->vMax, pBounds->vMax);
    return true;
}

