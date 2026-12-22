// Marks a node as hit when any of its live entries, moved by the node's offset, lies in front of the node's plane
// (the dot of the position and the plane above the plane's w on every lane), then does the same for every child.

#include <xmmintrin.h>

template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }

struct Entry_140773D40
{
    int nIndex;                         // 0x000
    char pad004[0x198 - 0x04];
    unsigned short nGeneration;         // 0x198
    char pad19A[0x1AC - 0x19A];
    bool bDead;                         // 0x1AC
    char pad1AD[0x1C0 - 0x1AD];
};

struct Table_140773D40
{
    char pad000[0x5F8];
    Entry_140773D40* pEntries;          // 0x5F8
    char pad600[0x604 - 0x600];
    int nCount;                         // 0x604
};

struct Item;
extern Item** g_00000001419966F8;   // 0x00000001419966F8

__m128 sub_0000000140762030(unsigned long long nHandle);   // 0x0000000140762030

struct Ref_140773D40
{
    char pad00[0x34];
    unsigned long long nHandle;         // 0x34
    char pad3C[0x40 - 0x3C];
};

struct Node_140773D40
{
    char pad000[0x18];
    Ref_140773D40* pRefs;               // 0x018
    char pad020[4];
    int nRefCount;                      // 0x024
    char pad028[0x90 - 0x28];
    __m128 vOffset;                     // 0x090
    char pad0A0[0x120 - 0xA0];
    bool bHit;                          // 0x120
    bool bEnabled;                      // 0x121
    char pad122[0x130 - 0x122];
    __m128 vPlane;                      // 0x130
    Node_140773D40* pChild;             // 0x140
    char pad148[8];
    Node_140773D40* pNext;              // 0x150
};

__forceinline bool IsLive_140773D40(unsigned long long nHandle)
{
    if (0x800 <= (unsigned short)(nHandle >> 48))
        return false;
    Table_140773D40* pTable = reinterpret_cast<Table_140773D40*>(g_00000001419966F8[(unsigned short)(nHandle >> 48)]);
    if (!pTable)
        return false;
    int nIndex = (int)nHandle;
    if ((unsigned int)nHandle == 0xFFFFFFFF)
        return false;
    if (nIndex < 0 || nIndex >= pTable->nCount)
        return false;
    if (pTable->pEntries[nIndex].nIndex != nIndex)
        return false;
    Entry_140773D40& tEntry = At(reinterpret_cast<Table_140773D40*>(g_00000001419966F8[(unsigned short)(nHandle >> 48)])->pEntries, nIndex);
    if ((unsigned short)(nHandle >> 32) != tEntry.nGeneration)
        return false;
    return !tEntry.bDead;
}

__forceinline __m128 Dot3_140773D40(__m128 V1, __m128 V2)
{
    __m128 vDot = _mm_mul_ps(V1, V2);
    __m128 vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    return _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(0, 0, 0, 0));
}

// 0x0000000140773D40
void sub_0000000140773D40(Node_140773D40* pNode)
{
    if (pNode->bEnabled)
    {
        pNode->bHit = false;
        for (long long i = 0; i < pNode->nRefCount; ++i)
        {
            const unsigned long long nHandle = pNode->pRefs[i].nHandle;
            if (!IsLive_140773D40(nHandle))
                continue;
            const __m128 vPlane = pNode->vPlane;
            const __m128 vDot = Dot3_140773D40(_mm_add_ps(sub_0000000140762030(nHandle), pNode->vOffset), vPlane);
            const __m128 vW = _mm_shuffle_ps(vPlane, vPlane, _MM_SHUFFLE(3, 3, 3, 3));
            if (_mm_movemask_ps(_mm_cmplt_ps(vW, vDot)) == 0xF)
            {
                pNode->bHit = true;
                break;
            }
        }
    }
    for (Node_140773D40* pChild = pNode->pChild; pChild; pChild = pChild->pNext)
        sub_0000000140773D40(pChild);
}
