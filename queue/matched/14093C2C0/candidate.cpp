extern int g_0000000141D38140;   // 0x0000000141D38140

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pMemory, (int)nSize);
            else
                sub_00000001407E3030(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 8, 0);
    return sub_00000001407E2E00(pMemory, nSize, 8, 0);
}

#include <xmmintrin.h>
struct Vector3_14093C2C0
{
    float a[3];

    Vector3_14093C2C0(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    Vector3_14093C2C0(const Vector3_14093C2C0& t) { for (int i = 0; i < 3; ++i) a[i] = t.a[i]; }
};
inline float MinOf(const float& a, const float& b) { return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a), _mm_set_ss(b))); }
inline float MaxOf(const float& a, const float& b) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&a), _mm_set_ss(b))); }

inline Vector3_14093C2C0 Min(const Vector3_14093C2C0& a, const Vector3_14093C2C0& b)
{
    float r[3];
    for (int i = 0; i < 3; ++i)
        r[i] = MinOf(a.a[i], b.a[i]);
    return Vector3_14093C2C0(r[0], r[1], r[2]);
}
inline Vector3_14093C2C0 Max(const Vector3_14093C2C0& a, const Vector3_14093C2C0& b)
{
    float r[3];
    for (int i = 0; i < 3; ++i)
        r[i] = MaxOf(a.a[i], b.a[i]);
    return Vector3_14093C2C0(r[0], r[1], r[2]);
}
struct Box_14093C2C0
{
    Vector3_14093C2C0 tMin;                 // 0x00
    Vector3_14093C2C0 tMax;                 // 0x0C

    void Add(const Box_14093C2C0& tOther)
    {
        tMin = Min(tMin, tOther.tMin);
        tMax = Max(tMax, tOther.tMax);
    }
};
struct Shape_14093C2C0
{
    char pad0x00[0x08];
    Box_14093C2C0 tBox;                     // 0x08
};

struct Item_14093C2C0
{
    int n0x00;
    int nCount;                             // 0x04
    Shape_14093C2C0* pShape;                // 0x08
};

struct Array_14093C2C0
{
    Item_14093C2C0** pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * 8);
        if (!pNew)
            return false;
        pData = (Item_14093C2C0**)pNew;
        nCapacity = nCount;
        return true;
    }

    int Add(Item_14093C2C0* pItem)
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
            if (!SetCapacity(nGrow))
                return g_0000000141D38140;
        }
        nSize = nIndex + 1;
        Item_14093C2C0** ppSlot = &pData[nIndex];
        if (ppSlot)
            *ppSlot = pItem;
        return nIndex;
    }
};

struct Index_14092FA30
{
    char pad0x00[0x08];
};

struct Group_14093C2C0
{
    char pad0x00[0x360];
    Array_14093C2C0 tItems;                 // 0x360
    Index_14092FA30 tIndex;                 // 0x370
    char pad0x378[0x3EC - 0x378];
    int nCount;                             // 0x3EC
    Box_14093C2C0 tBounds;                  // 0x3F0
    unsigned int nMaxItems;                 // 0x408; -1: no limit
};

int* sub_0000000140941650(Index_14092FA30* pIndex, int* pId, void* pKey);   // 0x0000000140941650
// iblis: differs returns pId, which this caller reads the id through

// Adds an item under its key and grows the group's count and bounds by the item's. False when the group is full or
// memory runs out.
// 0x000000014093C2C0
bool sub_000000014093C2C0(Group_14093C2C0* pThis, Item_14093C2C0* pItem, void* pKey)
{
    if (pThis->nMaxItems != (unsigned int)-1 && pThis->tItems.nSize >= pThis->nMaxItems)
        return false;

    int nId;
    if (*sub_0000000140941650(&pThis->tIndex, &nId, pKey) == g_0000000141D38140)
        return false;

    if (pThis->tItems.Add(pItem) == g_0000000141D38140)
        return false;

    pThis->nCount += pItem->nCount;
    const Shape_14093C2C0* pShape = pItem->pShape;
    pThis->tBounds.Add(pShape->tBox);
    return true;
}


