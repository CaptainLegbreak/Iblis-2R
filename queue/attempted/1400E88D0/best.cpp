// Insertion-sorts a singly linked list of named records (name at +0, next at +0x148) by name, stable, and returns
// the new head.
#include <cstring>

struct Named_1400E88D0
{
    char szName[0x148];                     // 0x000
    Named_1400E88D0* pNext;                 // 0x148
};

// 0x00000001400E88D0
Named_1400E88D0* sub_00000001400E88D0(Named_1400E88D0* pList)
{
    Named_1400E88D0* pSorted = nullptr;
    Named_1400E88D0* pNode = pList;
    while (pNode)
    {
        Named_1400E88D0** ppLink = &pNode->pNext;
        Named_1400E88D0* pNext = *ppLink;
        Named_1400E88D0* pAfter = nullptr;
        Named_1400E88D0* p = pSorted;
        while (p)
        {
            Named_1400E88D0* pCandidate = p;
            p = p->pNext;
            if (strcmp(pNode->szName, pCandidate->szName) >= 0)
                pAfter = pCandidate;
        }
        if (pAfter)
        {
            *ppLink = pAfter->pNext;
            pAfter->pNext = pNode;
        }
        else
        {
            *ppLink = pSorted;
            pSorted = pNode;
        }
        pNode = pNext;
    }
    return pSorted;
}
