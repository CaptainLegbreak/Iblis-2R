#include <string.h>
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

typedef void* (__thiscall *AllocateFunction_1406FDB70)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
static inline void* AllocMemory(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
    const AllocateFunction_1406FDB70 pfnAllocate = (*(AllocateFunction_1406FDB70**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}
static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

// The adjacency lists of a small graph: each node's first edge and edge count, and the edge targets.
struct Graph_14072BE80
{
    void* p0;                               // 0x00
    short* pEdges;                          // 0x08
    short* pFirstEdge;                      // 0x10, by node
    short* pEdgeCount;                      // 0x18, by node
    int nNodes;                             // 0x20
};
int sub_000000014072BE80(void* pContext, unsigned char* pVisited, short* pOrder, int nCount, short nNode,
                         Graph_14072BE80* pGraph, void* pUnused, int nUnused);   // 0x000000014072BE80

// The nodes of a graph in the order in which a walk from each root reaches them, and how many each root reached.
struct Walks_14072BC80
{
    short* pOrder;                          // 0x00
    unsigned char* pReached;                // 0x08, by root: in the same block, after the order
    int nRoots;                             // 0x10
    int nNodes;                             // 0x14
};

// Walks the graph from each root and keeps the order in a block of the exact size.
// 0x000000014072BC80
void sub_000000014072BC80(Walks_14072BC80* pWalks, Graph_14072BE80* pGraph, const short* pRoots, int nRoots)
{
    pWalks->nRoots = nRoots;
    pWalks->nNodes = pGraph->nNodes;
    short* const pOrder = (short*)AllocMemory(pWalks->nNodes * 3 + ((pWalks->nNodes + 7) >> 3));
    unsigned char* const pReached = (unsigned char*)(pOrder + pWalks->nNodes);
    unsigned char* const pVisited = pReached + pWalks->nNodes;
    memset(pVisited, 0, (pWalks->nNodes + 7) >> 3);
    for (int i = 0; i < nRoots; ++i)
        {
        const short nRoot = pRoots[i];
        pVisited[nRoot >> 3] |= (unsigned char)(1 << (nRoot & 7));
        }
    int nCount = 0;
    for (int i = 0; i < nRoots; ++i)
    {
        const int nFirst = nCount;
        const short nRoot = pRoots[i];
        pOrder[nCount] = nRoot;
        nCount = sub_000000014072BE80(pWalks, pVisited, pOrder, nCount + 1, nRoot, pGraph, 0, 0);
        pReached[i] = (unsigned char)(nCount - nFirst);
    }
    pWalks->pOrder = (short*)AllocMemory(nCount * 2 + nRoots);
    pWalks->pReached = (unsigned char*)(pWalks->pOrder + nCount);
    memcpy(pWalks->pReached, pReached, nRoots);
    memcpy(pWalks->pOrder, pOrder, nCount * sizeof(short));
    FreeMemory(pOrder);
}
