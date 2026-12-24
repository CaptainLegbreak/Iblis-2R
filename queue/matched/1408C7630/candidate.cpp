extern int g_0000000141C48F60;   // 0x0000000141C48F60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, (int)nSize);
            else
                sub_0000000140771F10(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}

#include <xmmintrin.h>
struct Vector3_1408C7630
{
    float a[3];

    Vector3_1408C7630(float x, float y, float z) { a[0] = x; a[1] = y; a[2] = z; }
    Vector3_1408C7630(const Vector3_1408C7630& t) { for (int i = 0; i < 3; ++i) a[i] = t.a[i]; }
};
inline float MinOf(const float& a, const float& b) { return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a), _mm_set_ss(b))); }
inline float MaxOf(const float& a, const float& b) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&a), _mm_set_ss(b))); }

inline Vector3_1408C7630 Min(const Vector3_1408C7630& a, const Vector3_1408C7630& b)
{
    float r[3];
    for (int i = 0; i < 3; ++i)
        r[i] = MinOf(a.a[i], b.a[i]);
    return Vector3_1408C7630(r[0], r[1], r[2]);
}
inline Vector3_1408C7630 Max(const Vector3_1408C7630& a, const Vector3_1408C7630& b)
{
    float r[3];
    for (int i = 0; i < 3; ++i)
        r[i] = MaxOf(a.a[i], b.a[i]);
    return Vector3_1408C7630(r[0], r[1], r[2]);
}
struct Box_1408C7630
{
    Vector3_1408C7630 tMin;                 // 0x00
    Vector3_1408C7630 tMax;                 // 0x0C

    void Add(const Box_1408C7630& tOther)
    {
        tMin = Min(tMin, tOther.tMin);
        tMax = Max(tMax, tOther.tMax);
    }
};
struct Shape_1408C7630
{
    char pad0x00[0x08];
    Box_1408C7630 tBox;                     // 0x08
};

struct Item_1408C7630
{
    int n0x00;
    int nCount;                             // 0x04
    Shape_1408C7630* pShape;                // 0x08
};

struct Array_1408C7630
{
    Item_1408C7630** pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * 8);
        if (!pNew)
            return false;
        pData = (Item_1408C7630**)pNew;
        nCapacity = nCount;
        return true;
    }

    int Add(Item_1408C7630* pItem)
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
            if (!SetCapacity(nGrow))
                return g_0000000141C48F60;
        }
        nSize = nIndex + 1;
        Item_1408C7630** ppSlot = &pData[nIndex];
        if (ppSlot)
            *ppSlot = pItem;
        return nIndex;
    }
};

struct Index_1408BE1C0
{
    char pad0x00[0x08];
};

struct Group_1408C7630
{
    char pad0x00[0x270];
    Array_1408C7630 tItems;                 // 0x270
    Index_1408BE1C0 tIndex;                 // 0x280
    char pad0x288[0x31C - 0x288];
    int nCount;                             // 0x31C
    Box_1408C7630 tBounds;                  // 0x320
    unsigned int nMaxItems;                 // 0x338; -1: no limit
};

int* sub_00000001408CFDE0(Index_1408BE1C0* pIndex, int* pId, void* pKey);   // 0x00000001408CFDE0
// iblis: differs returns pId, which this caller reads the id through

// Adds an item under its key and grows the group's count and bounds by the item's. False when the group is full or
// memory runs out.
// 0x00000001408C7630
bool sub_00000001408C7630(Group_1408C7630* pThis, Item_1408C7630* pItem, void* pKey)
{
    if (pThis->nMaxItems != (unsigned int)-1 && pThis->tItems.nSize >= pThis->nMaxItems)
        return false;

    int nId;
    if (*sub_00000001408CFDE0(&pThis->tIndex, &nId, pKey) == g_0000000141C48F60)
        return false;

    if (pThis->tItems.Add(pItem) == g_0000000141C48F60)
        return false;

    pThis->nCount += pItem->nCount;
    const Shape_1408C7630* pShape = pItem->pShape;
    pThis->tBounds.Add(pShape->tBox);
    return true;
}


