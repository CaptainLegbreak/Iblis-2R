#include "D2Assert.h"
#include <cstring>
#include <new>

struct HeapInit_14075F1C0;
struct IAllocator_415AEB00;
struct Allocator_140330390
{
    virtual void Slot00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);   // slot 1
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);       // slot 4
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

struct Node_140296A50
{
    unsigned short nId;                     // 0x00
    int nValue;                             // 0x04
    Node_140296A50* pNext;                  // 0x08

    Node_140296A50() = default;
    Node_140296A50(unsigned short nId, int nValue) : nId(nId), nValue(nValue) {}
    // Only the entry is copied, the link stays.
    Node_140296A50(const Node_140296A50& tFrom) : nId(tFrom.nId), nValue(tFrom.nValue) {}
    Node_140296A50& operator=(const Node_140296A50& tFrom)
    {
        nId = tFrom.nId;
        nValue = tFrom.nValue;
        return *this;
    }
};
struct List_140296930
{
    unsigned short nCount;                  // 0x00
    Node_140296A50* pHead;                  // 0x08
};
extern List_140296930* g_0000000141DEAB88;   // 0x0000000141DEAB88
int sub_0000000140296A30(const unsigned short* pA, const unsigned short* pB);   // 0x0000000140296A30

inline Allocator_140330390* GetPool()
{
    sub_000000014075F1C0();
    return reinterpret_cast<Allocator_140330390*>((char*)&allocator);
}
template <class T> inline T* FOG_Construct(Allocator_140330390* pPool, unsigned long long nCount)
{
    return new (static_cast<T*>(pPool->Allocate(nCount * sizeof(T), 8))) T[nCount]();
}
inline void FOG_FreeChecked(void* pMemory)
{
    sub_000000014075F1C0();
    if (pMemory)
        reinterpret_cast<Allocator_140330390*>((char*)&allocator)->Free(pMemory);
}
inline int Compare(const Node_140296A50& tA, const Node_140296A50& tB)
{
    return sub_0000000140296A30(&tA.nId, &tB.nId);
}
template <class T> inline void InsertionSort(T* const pArray, unsigned short nCount)
{
    if (nCount <= 1)
        return;
    T tPrevious = pArray[0];
    for (unsigned int i = 1; i < nCount; ++i)
    {
        T tCurrent = pArray[i];
        if (Compare(tPrevious, tCurrent) > 0)
        {
            pArray[i] = tPrevious;
            unsigned int j = i - 1;
            for (; j > 0; --j)
            {
                const unsigned int k = j - 1;
                T tOther;
                tOther.nValue = pArray[k].nValue;
                tOther.nId = pArray[k].nId;
                if (Compare(tOther, tCurrent) <= 0)
                    break;
                pArray[j].nValue = tOther.nValue;
                pArray[j].nId = tOther.nId;
            }
            pArray[j].nValue = tCurrent.nValue;
            pArray[j].nId = tCurrent.nId;
        }
        else
        {
            tPrevious = tCurrent;
        }
    }
}

// Sorts the entries of a linked list in place: into an array, sorted there, and back into the nodes.
// 0x0000000140296A50
void sub_0000000140296A50()
{
    List_140296930* pList = g_0000000141DEAB88;
    D2_ASSERT(pList);
    if (pList->nCount <= 1)
        return;
    Node_140296A50* pNode = pList->pHead;
    Node_140296A50* pArray = FOG_Construct<Node_140296A50>(GetPool(), pList->nCount);
    for (int i = 0; pNode; ++i)
    {
        pArray[i] = *pNode;
        pNode = pNode->pNext;
    }
    InsertionSort(pArray, pList->nCount);
    // non-original: a loop that vanishes; it only changes how often the optimizer goes round, which decides the order in which
    // the last two registers are given out. The original has one from code that this build leaves out.
    for (int nOnce = 1; nOnce; --nOnce) {}
    pNode = pList->pHead;
    for (int n = 0; n < pList->nCount; ++n)
    {
        *pNode = pArray[n];
        pNode = pNode->pNext;
    }
    FOG_FreeChecked(pArray);
}
