#include <xmmintrin.h>

struct Node_140727F40 { int index; float value; };
struct Heap_140727F40;
static void sub_0000000140727F40(Heap_140727F40* h, int index, float value);
struct Heap_140727F40
{
    Node_140727F40** p;                     // 0x00
    int nCapacity;                          // 0x08
    int nCount;                             // 0x0C

    void Remove(int nIndex)
    {
        Node_140727F40* pRemoved = p[nIndex];
        --nCount;
        if (nCount != 0 && nIndex != nCount)
        {
            p[nIndex] = p[nCount];
            p[nIndex]->index = nIndex;
            Node_140727F40* pMoved = p[nIndex];
            float fValue = pMoved->value;
            pMoved->value = pRemoved->value;
            sub_0000000140727F40(this, nIndex, fValue);
            p[nCount] = nullptr;
            pRemoved->index = -1;
        }
        else
            p[nCount] = nullptr;
    }
};
void sub_0000000140727FE0(Heap_140727F40*,int); // 0x0000000140727FE0
inline void Swap_140727F40(Heap_140727F40*h,int i,int j){auto p=h->p[i];h->p[i]=h->p[j];h->p[j]=p;h->p[i]->index=i;h->p[j]->index=j;}
// Changes a node's value and restores the heap. Defined here, static, so that its registers are known, as LTCG knew them.
// 0x0000000140727F40
static __declspec(noinline) void sub_0000000140727F40(Heap_140727F40*h,int index,float value){auto node=h->p[index];if(value<node->value){node->value=value;while(index>0){int parent=(index-1)/2;auto p=h->p[parent];if(!(value<p->value))break;Swap_140727F40(h,parent,index);index=parent;}}else if(value>node->value){node->value=value;sub_0000000140727FE0(h,index);}}

struct Plane_140729830;

struct Item_140729830
{
    int nHeapIndex;                         // 0x00
    Item_140729830* pPrev;                  // 0x08
    Item_140729830* pNext;                  // 0x10
    Plane_140729830* pPlane;                // 0x18
    char pad20[0x30 - 0x20];
    __m128 vPosition;                       // 0x30
};

struct Plane_140729830
{
    char pad00[0x10];
    Item_140729830* pItems;                 // 0x10
    char pad18[0x30 - 0x18];
    __m128 vNormal;                         // 0x30
    __m128 vPoint;                          // 0x40
    char pad50[0x64 - 0x50];
    int bDisabled;                          // 0x64
};

struct Scene_140729830
{
    char pad000[0x450];
    int nPlanes;                            // 0x450
    Plane_140729830* apPlanes[(0xC70 - 0x458) / 8];   // 0x458
    Item_140729830* pPending;               // 0xC70
    Heap_140727F40* pHeap;                  // 0xC78
    char padC80[0xCB0 - 0xC80];
    float fMinDistance;                     // 0xCB0

    void AssignPending();
};

static __forceinline float Dot3(__m128 v)
{
    __m128 yz = _mm_shuffle_ps(v, v, 0x99);
    return _mm_cvtss_f32(_mm_add_ss(_mm_add_ss(v, yz), _mm_shuffle_ps(yz, yz, 0x55)));
}

// Puts each pending item on the enabled plane it lies farthest in front of (beyond the minimum distance), keyed in
// the heap by minus that distance; items in front of no plane leave the heap. Empties the pending list.
// 0x0000000140729830
void Scene_140729830::AssignPending()
{
    Item_140729830* pItem = pPending;
    const __m128 vSign = _mm_set_ss(-0.0f);
    while (pItem)
    {
        Item_140729830* pNext = pItem->pNext;
        Plane_140729830* pBest = nullptr;
        float fBest = fMinDistance;
        for (int i = 0; i < nPlanes; ++i)
        {
            Plane_140729830* pPlane = apPlanes[i];
            if (pPlane->bDisabled != 1)
            {
                float fDistance = Dot3(_mm_mul_ps(_mm_sub_ps(pItem->vPosition, pPlane->vPoint), pPlane->vNormal));
                if (fDistance > fBest)
                {
                    fBest = fDistance;
                    pBest = pPlane;
                }
            }
        }
        if (pBest)
        {
            sub_0000000140727F40(pHeap, pItem->nHeapIndex, _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(fBest), vSign)));
            pItem->pPlane = pBest;
            pItem->pPrev = nullptr;
            pItem->pNext = pBest->pItems;
            if (pBest->pItems)
                pBest->pItems->pPrev = pItem;
            pBest->pItems = pItem;
        }
        else
        {
            pHeap->Remove(pItem->nHeapIndex);
            pItem->pPlane = nullptr;
            pItem->pPrev = nullptr;
            pItem->pNext = nullptr;
        }
        pItem = pNext;
    }
    pPending = nullptr;
}
