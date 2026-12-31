#include <string.h>

struct StringListNode
{
    void* pData;                    // 0x00
    StringListNode* pNext;                // 0x08
};

struct StringList
{
    StringListNode* pCurrent;             // 0x00
    StringListNode* pHead;
    StringListNode* pTail;
    int nSize;                      // 0x18
    int nCurrentIndex;              // 0x1C
};

struct Enumeration
{
    void* pBaseContext;
    void* pContext;                 // 0x08
};

static void* GetNext(StringList* pList)
{
    StringListNode* pCurrent = nullptr;
    if (pList == nullptr || pList->pCurrent == nullptr)
        return nullptr;
    pCurrent = pList->pCurrent;
    pList->pCurrent = pCurrent->pNext;
    pList->nCurrentIndex++;
    return pCurrent->pData;
}

// Gives the next string of an enumeration over a list, and its length; null when the status holds an error.
// 0x00000001413A9FF0
const char* sub_00000001413A9FF0(Enumeration* pEnumeration, int* pLength, int* pStatus)
{
    const char* s;
    if (*pStatus > 0)
        return nullptr;
    s = (const char*)GetNext((StringList*)(pEnumeration->pContext));
    if (s != nullptr && pLength != nullptr)
        *pLength = (int)strlen(s);
    return s;
}
