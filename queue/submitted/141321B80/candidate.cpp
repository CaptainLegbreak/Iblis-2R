// Appends a node to a singly linked list under the list's spin lock.
#include <intrin.h>

struct Node_141321B80
{
    Node_141321B80* pNext;                  // 0x00
};

struct List_141321B80
{
    Node_141321B80* pFirst;                 // 0x00
    long nLock;                             // 0x08
};

// 0x0000000141321B80
void sub_0000000141321B80(List_141321B80* pList, Node_141321B80* pNode)
{
    while (_InterlockedCompareExchange(&pList->nLock, 1, 0) != 0)
        _mm_pause();
    if (!pList->pFirst)
    {
        pList->pFirst = pNode;
    }
    else
    {
        Node_141321B80* pLast = pList->pFirst;
        while (pLast->pNext)
            pLast = pLast->pNext;
        pLast->pNext = pNode;
        pNode->pNext = nullptr;
    }
    _InterlockedExchange(&pList->nLock, 0);
}
