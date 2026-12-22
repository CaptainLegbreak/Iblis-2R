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

#include <xmmintrin.h>
struct Vector3_1409388F0
{
    float a[3];

    Vector3_1409388F0(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    Vector3_1409388F0(const Vector3_1409388F0& t) { for (int i = 0; i < 3; ++i) a[i] = t.a[i]; }
};
inline float MinOf(const float& a, const float& b) { return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a), _mm_set_ss(b))); }
inline float MaxOf(const float& a, const float& b) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&a), _mm_set_ss(b))); }

inline Vector3_1409388F0 Min_1409388F0(const Vector3_1409388F0& a, const Vector3_1409388F0& b)
{
    float r[3];
    for (int i = 0; i < 3; ++i)
        r[i] = MinOf(a.a[i], b.a[i]);
    return Vector3_1409388F0(r[0], r[1], r[2]);
}
inline Vector3_1409388F0 Max_1409388F0(const Vector3_1409388F0& a, const Vector3_1409388F0& b)
{
    float r[3];
    for (int i = 0; i < 3; ++i)
        r[i] = MaxOf(a.a[i], b.a[i]);
    return Vector3_1409388F0(r[0], r[1], r[2]);
}

struct Bounds_1409388F0
{
    char unk0x00[0x08];
    Vector3_1409388F0 vMin;                 // 0x08
    Vector3_1409388F0 vMax;                 // 0x14
};

struct Item_1409388F0
{
    char unk0x00[0x04];
    int nCount;                             // 0x04
    Bounds_1409388F0* pBounds;              // 0x08
};

// A growable pointer array: grown by half plus 8 when full.
struct ItemArray_1409388F0
{
    Item_1409388F0** pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline int Add(Item_1409388F0* pItem)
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
        Item_1409388F0** pSlot = &pData[nIndex];
        if (pSlot)
            *pSlot = pItem;
        return nIndex;
    }
};

struct Batch_1409388F0
{
    char unk0x000[0x410];
    ItemArray_1409388F0 tItems;             // 0x410
    char tRefs[0x10];                       // 0x420  Array_140941650
    char unk0x430[0x4B4 - 0x430];
    int nTotal;                             // 0x4B4
    Vector3_1409388F0 vMin;                 // 0x4B8
    Vector3_1409388F0 vMax;                 // 0x4C4
    unsigned int nLimit;                    // 0x4D0  -1 for no limit
};

// Adds an item (and its reference) unless the batch is full, then grows the batch's count and bounds by it.
// 0x00000001409388F0
bool sub_00000001409388F0(Batch_1409388F0* pThis, Item_1409388F0* pItem, const Ref_140941650* pRef)
{
    if (pThis->nLimit != (unsigned int)-1 && pThis->tItems.nSize >= pThis->nLimit)
        return false;
    Index_140941650 tIndex;
    if (sub_0000000140941650((Array_140941650*)pThis->tRefs, &tIndex, pRef)->nIndex == g_0000000141D38140)
        return false;
    if (pThis->tItems.Add(pItem) == g_0000000141D38140)
        return false;
    pThis->nTotal += pItem->nCount;
    Bounds_1409388F0* pBounds = pItem->pBounds;
    pThis->vMin = Min_1409388F0(pThis->vMin, pBounds->vMin);
    pThis->vMax = Max_1409388F0(pThis->vMax, pBounds->vMax);
    return true;
}

