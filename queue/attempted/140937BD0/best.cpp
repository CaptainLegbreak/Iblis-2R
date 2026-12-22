#pragma strict_gs_check(on)
#include <new>

extern int g_0000000141D38140;   // 0x0000000141D38140

struct Array_1407E61B0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0

struct Index_140941650
{
    int nIndex;
};
struct Array_140941650;
struct Ref_140941650;
Index_140941650* sub_0000000140941650(Array_140941650* pArray, Index_140941650* pIndex, const Ref_140941650* pRef);   // 0x0000000140941650

struct Vector3_140937BD0
{
    float a[3];
};

inline Vector3_140937BD0 Min_140937BD0(const Vector3_140937BD0& v1, const Vector3_140937BD0& v2)
{
    Vector3_140937BD0 r;
    r.a[0] = v1.a[0] < v2.a[0] ? v1.a[0] : v2.a[0];
    r.a[1] = v1.a[1] < v2.a[1] ? v1.a[1] : v2.a[1];
    r.a[2] = v1.a[2] < v2.a[2] ? v1.a[2] : v2.a[2];
    return r;
}

inline Vector3_140937BD0 Max_140937BD0(const Vector3_140937BD0& v1, const Vector3_140937BD0& v2)
{
    Vector3_140937BD0 r;
    r.a[0] = v1.a[0] > v2.a[0] ? v1.a[0] : v2.a[0];
    r.a[1] = v1.a[1] > v2.a[1] ? v1.a[1] : v2.a[1];
    r.a[2] = v1.a[2] > v2.a[2] ? v1.a[2] : v2.a[2];
    return r;
}

struct Bounds_140937BD0
{
    char unk0x00[0x08];
    Vector3_140937BD0 vMin;                 // 0x08
    Vector3_140937BD0 vMax;                 // 0x14
};

struct Item_140937BD0
{
    char unk0x00[0x04];
    int nCount;                             // 0x04
    Bounds_140937BD0* pBounds;              // 0x08
};

// A growable pointer array: grown by half plus 8 when full.
struct ItemArray_140937BD0
{
    Item_140937BD0** pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline int Add(Item_140937BD0* pItem)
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
                    return g_0000000141D38140;
            }
            if (!sub_00000001407E61B0((Array_1407E61B0*)this, nGrow))
                return g_0000000141D38140;
        }
        nSize = nIndex + 1;
        Item_140937BD0** pSlot = &pData[nIndex];
        if (pSlot)
            *pSlot = pItem;
        return nIndex;
    }
};

struct Batch_140937BD0
{
    char unk0x000[0x270];
    ItemArray_140937BD0 tItems;             // 0x270
    char tRefs[0x10];                       // 0x280  Array_140941650
    char unk0x290[0x314 - 0x290];
    int nTotal;                             // 0x314
    Vector3_140937BD0 vMin;                 // 0x318
    Vector3_140937BD0 vMax;                 // 0x324
    unsigned int nLimit;                    // 0x330  -1 for no limit
};

// Adds an item (and its reference) unless the batch is full, then grows the batch's count and bounds by it.
// 0x0000000140937BD0
bool sub_0000000140937BD0(Batch_140937BD0* pThis, Item_140937BD0* pItem, const Ref_140941650* pRef)
{
    if (pThis->nLimit != (unsigned int)-1 && pThis->tItems.nSize >= pThis->nLimit)
        return false;
    Index_140941650 tIndex;
    if (sub_0000000140941650((Array_140941650*)pThis->tRefs, &tIndex, pRef)->nIndex == g_0000000141D38140)
        return false;
    if (pThis->tItems.Add(pItem) == g_0000000141D38140)
        return false;
    pThis->nTotal += pItem->nCount;
    Bounds_140937BD0* pBounds = pItem->pBounds;
    pThis->vMin = Min_140937BD0(pThis->vMin, pBounds->vMin);
    pThis->vMax = Max_140937BD0(pThis->vMax, pBounds->vMax);
    return true;
}
