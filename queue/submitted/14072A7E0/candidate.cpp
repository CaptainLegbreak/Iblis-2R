#include <string.h>
#include <emmintrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430
typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438

typedef void* (__thiscall *AllocateFunction_14072A7E0)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
static inline void* AllocMemory(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
    const AllocateFunction_14072A7E0 pfnAllocate = (*(AllocateFunction_14072A7E0**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}
static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

inline void* operator new(size_t, void* p) noexcept { return p; }
inline const int& Max(const int& a, const int& b) { return a > b ? a : b; }
inline const int& Min(const int& a, const int& b) { return a < b ? a : b; }

namespace
{
struct Node_14072A670;

struct alignas(16) Element_14072A670
{
    float aFirst[8];                        // 0x00
    Node_14072A670* pOwner;                 // 0x20
    int nNewIndex;                          // 0x28
    int nPad2C;                             // 0x2C
    float aSecond[8];                       // 0x30
};

struct Node_14072A670
{
    void* p00;                              // 0x00
    Element_14072A670* pElement;            // 0x08
    char unk0x10[0x10];
    Node_14072A670* pNext;                  // 0x20
};

struct List_14072A670
{
    void* p00;                              // 0x00
    Node_14072A670* pHead;                  // 0x08  a ring
    char unk0x10[0x10];
    List_14072A670* pNext;                  // 0x20
};

struct Mesh_14072A670
{
    void* p00;                              // 0x00
    Element_14072A670* pElements;           // 0x08
    int nElements;                          // 0x10
    char unk0x14[0x10];
    int nLists;                             // 0x24
    char unk0x28[0x14];
    int nNodes;                             // 0x3C
    char unk0x40[8];
    List_14072A670* pLists;                 // 0x48

    void Compact();
};

// Drops the elements no node uses: marks the used ones through the lists (counting lists and nodes again), numbers
// them, points the nodes at the new places and packs the array.
// 0x000000014072A670
__declspec(noinline) void Mesh_14072A670::Compact()
{
    for (int i = 0; i < nElements; ++i)
    {
        pElements[i].nNewIndex = -1;
        pElements[i].pOwner = nullptr;
    }
    nLists = 0;
    nNodes = 0;
    for (List_14072A670* pList = pLists; pList; pList = pList->pNext)
    {
        Node_14072A670* pNode = pList->pHead;
        do
        {
            pNode->pElement->pOwner = pNode;
            pNode = pNode->pNext;
            ++nNodes;
        } while (pNode != pList->pHead);
        ++nLists;
    }
    int nNew = 0;
    for (int i = 0; i < nElements; ++i)
    {
        if (pElements[i].pOwner)
            pElements[i].nNewIndex = nNew++;
    }
    for (List_14072A670* pList = pLists; pList; pList = pList->pNext)
    {
        Node_14072A670* pNode = pList->pHead;
        do
        {
            pNode->pElement = &pElements[pNode->pElement->nNewIndex];
            pNode = pNode->pNext;
        } while (pNode != pList->pHead);
    }
    for (int i = 0; i < nElements; ++i)
    {
        const int nIndex = pElements[i].nNewIndex;
        if (nIndex >= 0)
            pElements[nIndex] = pElements[i];
    }
    nElements = nNew;
}
}

struct HeapNode_140727FE0
{
    int nIndex;                             // 0x00
    float fKey;                             // 0x04
};
struct Heap_140727FE0
{
    HeapNode_140727FE0** pData;             // 0x00
    int nCapacity;                          // 0x08
    int nSize;                              // 0x0C
    bool bMade;                             // 0x10

    Heap_140727FE0() : pData(nullptr), nCapacity(0), nSize(0), bMade(false) {}
};
void sub_0000000140727FE0(Heap_140727FE0* pHeap, int nIndex);   // 0x0000000140727FE0

inline void SetCapacity(Heap_140727FE0* pHeap, int nCapacity)
{
    pHeap->pData = static_cast<HeapNode_140727FE0**>(AllocMemory(nCapacity * 8));
    for (int i = 0; i < nCapacity; ++i)
        pHeap->pData[i] = nullptr;
    pHeap->nCapacity = nCapacity;
    pHeap->nSize = 0;
}
inline HeapNode_140727FE0* PopMin(Heap_140727FE0* pHeap)
{
    if (!pHeap->nSize)
        return nullptr;
    HeapNode_140727FE0* const pNode = pHeap->pData[0];
    pNode->nIndex = -1;
    --pHeap->nSize;
    if (!pHeap->nSize)
    {
        pHeap->pData[0] = nullptr;
        return pNode;
    }
    pHeap->pData[0] = pHeap->pData[pHeap->nSize];
    pHeap->pData[0]->nIndex = 0;
    sub_0000000140727FE0(pHeap, 0);
    pHeap->pData[pHeap->nSize] = nullptr;
    return pNode;
}

struct HullVertex_14072A7E0
{
    char aUnk0x00[0x18];                    // 0x00
    void* p18;                              // 0x18
    char aUnk0x20[8];                       // 0x20
    int nIndex;                             // 0x28
    __m128 vPosition;                       // 0x30
    int n40;                                // 0x40
    char aUnk0x44[4];                       // 0x44
    bool b48;                               // 0x48
};
struct HullFace_14072A7E0
{
    int nIndex;                             // 0x00
    char aUnk0x04[0x1C];                    // 0x04
    HullFace_14072A7E0* pNext;              // 0x20
    char aUnk0x28[0x48];                    // 0x28
};
struct HullEdge_14072A7E0
{
    char aUnk0x00[0x38];                    // 0x00
};
struct HullBuilder_14072B980
{
    void* pMemory;                          // 0x000
    HullVertex_14072A7E0* pVertices;        // 0x008
    int nVertices;                          // 0x010
    HullFace_14072A7E0* pFacePool;          // 0x018
    int nMaxFaces;                          // 0x020
    int nFaces;                             // 0x024
    int n28;                                // 0x028
    HullEdge_14072A7E0* pEdgePool;          // 0x030
    int nMaxEdges;                          // 0x038
    int nEdges;                             // 0x03C
    int n40;                                // 0x040
    HullFace_14072A7E0* pFaces;             // 0x048
    char aUnk0x050[0xC28];                  // 0x050
    Heap_140727FE0* pHeap;                  // 0xC78
    __m128 vCenter;                         // 0xC80
    __m128 vC90;                            // 0xC90
    int nCA0;                               // 0xCA0
    float fArea;                            // 0xCA4
    float fVolume;                          // 0xCA8
    float fTolerance;                       // 0xCAC
    float fCB0;                             // 0xCB0
};
void sub_00000001407282A0(HullBuilder_14072B980* pBuilder);   // 0x00000001407282A0
void sub_0000000140728AB0(HullBuilder_14072B980* pBuilder, const __m128* pRelative, const __m128* pAbsolute);   // 0x0000000140728AB0
bool sub_0000000140728C50(HullBuilder_14072B980* pBuilder);   // 0x0000000140728C50
void sub_000000014072A2F0(HullBuilder_14072B980* pBuilder, HeapNode_140727FE0* pVertex);   // 0x000000014072A2F0
void sub_0000000140728900(HullBuilder_14072B980* pBuilder);   // 0x0000000140728900
inline HeapNode_140727FE0* PopVertex(HullBuilder_14072B980* pBuilder) { return PopMin(pBuilder->pHeap); }

static const __m128 g_0000000141578640 = { 0.0f, 0.0f, 0.0f, 0.0f };   // 0x0000000141578640

// Builds the hull of the given points with at most the given number of vertices.
// 0x000000014072A7E0
bool sub_000000014072A7E0(HullBuilder_14072B980* pBuilder, const __m128* pPoints, int nPoints, int nMaxVertices)
{
    sub_00000001407282A0(pBuilder);
    const int nVertices = Min(nPoints, nMaxVertices);
    pBuilder->nVertices = nPoints;
    const int nFaces = nVertices * 2 - 4;
    const int nEdges = nVertices * 3 - 6;
    pBuilder->nMaxFaces = nFaces * 3;
    pBuilder->nMaxEdges = nEdges * 6;
    const int nSize = static_cast<int>(pBuilder->nVertices * sizeof(HullVertex_14072A7E0) + pBuilder->nMaxFaces * sizeof(HullFace_14072A7E0) + pBuilder->nMaxEdges * sizeof(HullEdge_14072A7E0));
    pBuilder->pMemory = AllocMemory(nSize);
    memset(pBuilder->pMemory, 0, nSize);
    void* pMemory = pBuilder->pMemory;
    pBuilder->pVertices = static_cast<HullVertex_14072A7E0*>(pMemory);
    pMemory = static_cast<HullVertex_14072A7E0*>(pMemory) + pBuilder->nVertices;
    pBuilder->pFacePool = static_cast<HullFace_14072A7E0*>(pMemory);
    pMemory = static_cast<HullFace_14072A7E0*>(pMemory) + pBuilder->nMaxFaces;
    pBuilder->pEdgePool = static_cast<HullEdge_14072A7E0*>(pMemory);
    pBuilder->nFaces = 0;
    pBuilder->n28 = 0;
    pBuilder->nEdges = 0;
    pBuilder->n40 = 0;
    pBuilder->fCB0 = 0.0164041985f;
    for (int i = 0; i < pBuilder->nVertices; ++i)
    {
        HullVertex_14072A7E0* const pVertex = pBuilder->pVertices + i;
        pVertex->vPosition = pPoints[i];
        pVertex->nIndex = i;
        pVertex->n40 = i;
        pVertex->b48 = false;
        pVertex->p18 = nullptr;
    }
    const __m128 vAbsolute = _mm_set1_ps(0.0164041985f);
    const __m128 vRelative = _mm_set1_ps(1.00000007e-05f);
    sub_0000000140728AB0(pBuilder, &vRelative, &vAbsolute);
    pBuilder->pHeap = static_cast<Heap_140727FE0*>(AllocMemory(sizeof(Heap_140727FE0)));
    new (pBuilder->pHeap) Heap_140727FE0;
    SetCapacity(pBuilder->pHeap, pBuilder->nVertices);
    if (!sub_0000000140728C50(pBuilder))
        return false;
    const int nSteps = Max(0, nVertices - 4);
    for (int i = 0; i < nSteps; ++i)
    {
        HeapNode_140727FE0* const pVertex = PopVertex(pBuilder);
        if (!pVertex)
            break;
        sub_000000014072A2F0(pBuilder, pVertex);
    }
    pBuilder->vC90 = g_0000000141578640;
    pBuilder->nCA0 = -1;
    reinterpret_cast<Mesh_14072A670*>(pBuilder)->Compact();
    sub_0000000140728900(pBuilder);
    int nIndex = 0;
    for (HullFace_14072A7E0* pFace = pBuilder->pFaces; pFace; pFace = pFace->pNext)
    {
        pFace->nIndex = nIndex;
        ++nIndex;
    }
    return true;
}
