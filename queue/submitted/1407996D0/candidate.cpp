// Moves every node of a list either to a target (when it lies farther than the threshold along the target's
// direction: linked at the head of the target's list and its heap key set to minus that distance) or, with no
// target or too close, back to the free list.
#include <xmmintrin.h>

// A heap entry: its slot in the heap and its key.
struct HeapNode_140797CF0
{
    int nIndex;                         // 0x00
    float fKey;                         // 0x04
};

// A binary min-heap of node pointers.
struct Heap_140797CF0
{
    HeapNode_140797CF0** pData;         // 0x00
    int nCapacity;                      // 0x08
    int nSize;                          // 0x0C
};

// Sifts the node at nIndex down until neither child has a smaller key.
// 0x0000000140797CF0
static __declspec(noinline) void sub_0000000140797CF0(Heap_140797CF0* pHeap, int nIndex)
{
    int nLeft = 2 * nIndex + 1;
    int nRight = 2 * nIndex + 2;
    int nSmallest = nIndex;
    if (nLeft < pHeap->nSize && pHeap->pData[nIndex]->fKey > pHeap->pData[nLeft]->fKey)
        nSmallest = nLeft;
    if (nRight < pHeap->nSize && pHeap->pData[nSmallest]->fKey > pHeap->pData[nRight]->fKey)
        nSmallest = nRight;
    if (nSmallest != nIndex)
    {
        HeapNode_140797CF0* pNode = pHeap->pData[nIndex];
        pHeap->pData[nIndex] = pHeap->pData[nSmallest];
        pHeap->pData[nSmallest] = pNode;
        pHeap->pData[nIndex]->nIndex = nIndex;
        pHeap->pData[nSmallest]->nIndex = nSmallest;
        sub_0000000140797CF0(pHeap, nSmallest);
    }
}

struct Node_140797C50{int index;float value;};struct Heap_140797C50{Node_140797C50**p;};
inline void Swap_140797C50(Heap_140797C50*h,int i,int j){auto p=h->p[i];h->p[i]=h->p[j];h->p[j]=p;h->p[i]->index=i;h->p[j]->index=j;}
// 0x0000000140797C50
static __declspec(noinline) void sub_0000000140797C50(Heap_140797C50*h,int index,float value){auto node=h->p[index];if(value<node->value){node->value=value;while(index>0){int parent=(index-1)/2;auto p=h->p[parent];if(!(value<p->value))break;Swap_140797C50(h,parent,index);index=parent;}}else if(value>node->value){node->value=value;sub_0000000140797CF0(reinterpret_cast<Heap_140797CF0*>(h),index);}}


struct Target_1407996D0;

struct Node_1407996D0
{
    int nHeapIndex;                     // 0x00
    Node_1407996D0* pPrev;              // 0x08
    Node_1407996D0* pNext;              // 0x10
    Target_1407996D0* pTarget;          // 0x18
    char pad20[0x10];
    __m128 vPosition;                   // 0x30
};

struct NodeList_1407996D0
{
    char pad00[0x10];
    Node_1407996D0* pHead;              // 0x10
};

struct Target_1407996D0
{
    char pad00[0x10];
    Node_1407996D0* pHead;              // 0x10
    char pad18[0x18];
    __m128 vDirection;                  // 0x30
    __m128 vOrigin;                     // 0x40
};

struct System_1407996D0
{
    char pad000[0xC70];
    Node_1407996D0* pFree;              // 0xC70
    Heap_140797C50* pHeap;              // 0xC78
    char padC80[0x30];
    float fThreshold;                   // 0xCB0

    void MoveNodes(NodeList_1407996D0* pList, Target_1407996D0* pTarget);
};

// 0x00000001407996D0
void System_1407996D0::MoveNodes(NodeList_1407996D0* pList, Target_1407996D0* pTarget)
{
    Node_1407996D0* pNode = pList->pHead;
    if (!pNode)
        return;
    Node_1407996D0* pTail = pNode;
    while (pTail->pNext)
        pTail = pTail->pNext;
    if (!pTarget)
    {
        pTail->pNext = pFree;
        pFree = pNode;
    }
    else
    {
        do
        {
            Node_1407996D0* pNext = pNode->pNext;
            pNode->pNext = nullptr;
            pNode->pPrev = nullptr;
            pNode->pTarget = nullptr;
            __m128 vDelta = _mm_mul_ps(_mm_sub_ps(pNode->vPosition, pTarget->vOrigin), pTarget->vDirection);
            __m128 vYZ = _mm_shuffle_ps(vDelta, vDelta, _MM_SHUFFLE(2, 1, 2, 1));
            float fDistance = _mm_cvtss_f32(_mm_add_ss(_mm_add_ss(vDelta, vYZ), _mm_shuffle_ps(vYZ, vYZ, _MM_SHUFFLE(1, 1, 1, 1))));
            if (fDistance > fThreshold)
            {
                pNode->pTarget = pTarget;
                pNode->pNext = pTarget->pHead;
                if (pTarget->pHead)
                    pTarget->pHead->pPrev = pNode;
                pTarget->pHead = pNode;
                sub_0000000140797C50(pHeap, pNode->nHeapIndex, -fDistance);
            }
            else
            {
                pNode->pNext = pFree;
                pFree = pNode;
            }
            pNode = pNext;
        } while (pNode);
    }
    pList->pHead = nullptr;
}
