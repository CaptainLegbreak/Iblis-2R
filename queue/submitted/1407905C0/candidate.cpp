#include <xmmintrin.h>

// iblis: differs the box is two vectors here
struct sub_000000014078FDB0_Slot
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10
    void* pObject;
    int nNextFree;
    int nA;
    int nB;
    int nC;
    char pad38[8];
};

struct sub_000000014078FDB0_Pool
{
    sub_000000014078FDB0_Slot* pSlots;
    int nCapacity;
    int nUsed;
    int nFreeHead;
    int nRoot;                              // 0x14
};

// Returns a slot to the free list.
// 0x000000014078FDB0
static __declspec(noinline) void sub_000000014078FDB0(sub_000000014078FDB0_Pool* pPool, int nIndex)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [=]() mutable -> void
    {
        if (nIndex < 0 || pPool->nCapacity <= nIndex || pPool->nUsed == 0)
            return;
        pPool->pSlots[nIndex].nNextFree = pPool->nFreeHead;
        pPool->pSlots[nIndex].nA = 0x69F6BC7;
        pPool->pSlots[nIndex].nB = 0x69F6BC7;
        pPool->pSlots[nIndex].nC = -1;
        pPool->pSlots[nIndex].pObject = 0;
        pPool->nUsed--;
        pPool->nFreeHead = nIndex;
    }();
}

static __forceinline void Union(sub_000000014078FDB0_Slot& r, const sub_000000014078FDB0_Slot& a, const sub_000000014078FDB0_Slot& b)
{
    r.vMin = _mm_min_ps(a.vMin, b.vMin);
    r.vMax = _mm_max_ps(a.vMax, b.vMax);
}
static __forceinline int Max(int a, int b) { return a > b ? a : b; }
static __forceinline const int& MaxRef(const int& a, const int& b) { return a > b ? a : b; }

// Removes a leaf from the box tree: its sibling takes the parent's place, and the boxes and heights above are refitted.
// nNextFree is the parent, nA and nB the children, nC the height of a node in use.
// 0x00000001407905C0
void sub_00000001407905C0(sub_000000014078FDB0_Pool* pPool, int nIndex)
{
    if (nIndex < 0 || pPool->nCapacity <= nIndex || pPool->pSlots[nIndex].nC != 0)
        return;
    if (nIndex == pPool->nRoot)
    {
        pPool->nRoot = -1;
        return;
    }
    int nParent = pPool->pSlots[nIndex].nNextFree;
    int nGrand = pPool->pSlots[nParent].nNextFree;
    int nSibling = pPool->pSlots[nParent].nA;
    if (nSibling == nIndex)
        nSibling = pPool->pSlots[nParent].nB;
    if (nGrand != -1)
    {
        if (pPool->pSlots[nGrand].nA == nParent)
            pPool->pSlots[nGrand].nA = nSibling;
        else
            pPool->pSlots[nGrand].nB = nSibling;
        pPool->pSlots[nSibling].nNextFree = nGrand;
        sub_000000014078FDB0(pPool, nParent);
        for (int i = nGrand; i != -1; i = pPool->pSlots[i].nNextFree)
        {
            int nA = pPool->pSlots[i].nA;
            int nB = pPool->pSlots[i].nB;
            Union(pPool->pSlots[i], pPool->pSlots[nA], pPool->pSlots[nB]);
            pPool->pSlots[i].nC = Max(pPool->pSlots[nA].nC, pPool->pSlots[nB].nC) + 1;
        }
    }
    else
    {
        pPool->nRoot = nSibling;
        pPool->pSlots[nSibling].nNextFree = -1;
        sub_000000014078FDB0(pPool, nParent);
    }
}
