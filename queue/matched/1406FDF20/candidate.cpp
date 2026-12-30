#include <xmmintrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438
typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430

static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}


struct SmallPtrArray_1406FD8F0;
void sub_00000001406FD8F0(SmallPtrArray_1406FD8F0* pArray, void* const* pValue);   // 0x00000001406FD8F0

// A growable array of ints that starts on its own 256-entry buffer.
struct IntArray_1406FE5A0
{
    int* pData;                             // 0x000
    int aInline[256];                       // 0x008
    int nSize;                              // 0x408
    int nCapacity;                          // 0x40C

    IntArray_1406FE5A0() : pData(aInline), nSize(0), nCapacity(256)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: turns the register choice to the original's
    }
    ~IntArray_1406FE5A0()
    {
        if (pData != aInline)
            FreeMemory(pData);
    }
    void PushBack(const int& nValue);       // 0x00000001406FE5A0
    int GetCount() const { return nSize; }
    int Pop()
    {
        --nSize;
        return pData[nSize];
    }
};

struct Bounds_1406FDF20
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10
};
inline bool Overlaps(const Bounds_1406FDF20& a, const Bounds_1406FDF20& b)
{
    return !(_mm_movemask_ps(_mm_or_ps(_mm_sub_ps(a.vMax, b.vMin), _mm_sub_ps(b.vMax, a.vMin))) & 7);
}
struct Node_1406FDF20
{
    Bounds_1406FDF20 tBounds;               // 0x00
    void* pUserData;                        // 0x20
    int nParent;                            // 0x28
    int nChildA;                            // 0x2C
    int nChildB;                            // 0x30
    int nHeight;                            // 0x34
    char aUnk0x38[8];                       // 0x38

    bool IsLeaf() const { return nHeight == 0; }
};
struct Tree_1406FDF20
{
    Node_1406FDF20* pNodes;                 // 0x00
    char aUnk0x08[0xC];                     // 0x08
    int nRoot;                              // 0x14
};
struct Filter_1406FDF20
{
    unsigned short nCategory;               // 0x00
    unsigned short nMask;                   // 0x02
    short nGroup;                           // 0x04
    unsigned char n06;                      // 0x06
    bool bAnyMask;                          // 0x07
};
struct Shape_1406FDF20
{
    char aUnk0x00[0x80];                    // 0x00
    Filter_1406FDF20 tFilter;               // 0x80
    char aUnk0x88[8];                       // 0x88
    unsigned short nGeneration;             // 0x90
    char aUnk0x92[0xE];                     // 0x92
};
struct World_1406FDF20
{
    char aUnk0x000[0x504];                  // 0x000
    unsigned short nWorld;                  // 0x504
    char aUnk0x506[0x122];                  // 0x506
    Shape_1406FDF20* pShapes;               // 0x628
};
struct ShapeId_1406FDF20
{
    int nIndex;                             // 0x00
    unsigned short nGeneration;             // 0x04
    unsigned short nWorld;                  // 0x06
};
struct Query_1406FDF20
{
    World_1406FDF20* pWorld;                // 0x00
    Filter_1406FDF20 tFilter;               // 0x08
    char aUnk0x10[0x18];                    // 0x10
    SmallPtrArray_1406FD8F0* pShapes;       // 0x28
};

template<class T> inline T AbsT(T n) { return n < T(0) ? T(-n) : n; }
inline short Abs(short n) { return AbsT(n); }
inline bool ShouldCollide(const Filter_1406FDF20& a, const Filter_1406FDF20& b)
{
    if (!a.bAnyMask)
    {
        if (!(a.nMask & b.nCategory) || !(a.nCategory & b.nMask))
            return false;
    }
    else if (!(a.nMask & b.nCategory))
        return false;
    else
        return true;
    if (!a.nGroup && !b.nGroup)
        return true;
    if (static_cast<short>(Abs(a.nGroup)) == static_cast<short>(Abs(b.nGroup)))
        return a.nGroup > 0 && b.nGroup > 0;
    return a.nGroup <= 0 && b.nGroup <= 0;
}
struct ShapeView_1406FDF20
{
    const Shape_1406FDF20* pData;           // 0x00
};
inline const Shape_1406FDF20* At(const Shape_1406FDF20* pShapes, int n)
{
    ShapeView_1406FDF20 tView;
    tView.pData = pShapes;
    ShapeView_1406FDF20& rView = tView;
    rView.pData += n;
    return rView.pData;
}
inline void AddShape(Query_1406FDF20* pQuery, int nShape)
{
    const Shape_1406FDF20* pShape = At(pQuery->pWorld->pShapes, nShape);
    if (!ShouldCollide(pQuery->tFilter, pShape->tFilter))
        return;
    ShapeId_1406FDF20 tId;
    tId.nWorld = pQuery->pWorld->nWorld;
    tId.nGeneration = pShape->nGeneration;
    tId.nIndex = nShape;
    sub_00000001406FD8F0(pQuery->pShapes, reinterpret_cast<void* const*>(&tId));
}

// Collects the shapes whose bounds overlap the given ones and that the query's filter lets through.
// 0x00000001406FDF20
void sub_00000001406FDF20(const Tree_1406FDF20* pTree, Query_1406FDF20* const* ppQuery, const Bounds_1406FDF20* pBounds)
{
    const Bounds_1406FDF20 tBounds = *pBounds;
    if (pTree->nRoot == -1)
        return;
    IntArray_1406FE5A0 tStack;
    tStack.PushBack(pTree->nRoot);
    const Node_1406FDF20* const pNodes = pTree->pNodes;
    while (tStack.GetCount() > 0)
    {
        const int nNode = tStack.Pop();
        const Node_1406FDF20* const pNode = &pNodes[nNode];
        if (Overlaps(pNode->tBounds, tBounds))
        {
            if (pNode->IsLeaf())
                AddShape(*ppQuery, (int)reinterpret_cast<long long>(pNode->pUserData));
            else
            {
                tStack.PushBack(pNode->nChildA);
                tStack.PushBack(pNode->nChildB);
            }
        }
    }
}
