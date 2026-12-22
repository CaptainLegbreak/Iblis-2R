struct _RTL_CRITICAL_SECTION { void* a[5]; };
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION* p);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION* p);

struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;      // 0x00
    RBNode_140820CD0* pLeft;        // 0x08
    RBNode_140820CD0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};
struct RBTree_14134D970
{
    RBNode_140820CD0* pRoot;                // 0x00
    RBNode_140820CD0* pLeftmost;            // 0x08
    RBNode_140820CD0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
struct MapNode_14134D640 : RBNode_140820CD0
{
    unsigned long long nKey;        // 0x20
};
RBNode_140820CD0* sub_000000014134D970(RBTree_14134D970* pTree, RBNode_140820CD0* pZ);   // 0x000000014134D970

struct Node_14134D7B0;
void sub_000000014134D7B0(void* pTree, Node_14134D7B0* pNode);   // 0x000000014134D7B0

inline RBNode_140820CD0* Next_14134D640(RBNode_140820CD0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        RBNode_140820CD0* pParent = pNode->pParent;
        while (pNode == pParent->pRight)
        {
            pNode = pParent;
            pParent = pParent->pParent;
        }
        if (pNode->pRight != pParent)
            pNode = pParent;
    }
    return pNode;
}

// Erases every entry with the key (clearing the whole tree at once when that is all of it); returns how many went.
// 0x000000014134D640
static __declspec(noinline) unsigned long long sub_000000014134D640(RBTree_14134D970* pTree, const unsigned long long& nKey)
{
    RBNode_140820CD0* pEnd = (RBNode_140820CD0*)pTree;
    RBNode_140820CD0* pFirst;
    RBNode_140820CD0* pNode = pTree->pRoot;
    RBNode_140820CD0* pLast = pEnd;
    for (;;)
    {
        if (!pNode)
        {
            pFirst = pLast;
            break;
        }
        if (((MapNode_14134D640*)pNode)->nKey < nKey)
            pNode = pNode->pRight;
        else if (nKey < ((MapNode_14134D640*)pNode)->nKey)
        {
            pLast = pNode;
            pNode = pNode->pLeft;
        }
        else
        {
            pFirst = pNode;
            pLast = Next_14134D640(pNode);
            break;
        }
    }

    unsigned long long nOldCount = pTree->nCount;
    if (pFirst == pTree->pLeftmost && pLast == pEnd)
    {
        sub_000000014134D7B0(pTree, (Node_14134D7B0*)pTree->pRoot);
        pTree->pLeftmost = pEnd;
        pTree->pRoot = nullptr;
        pTree->nCount = 0;
        pTree->pRightmost = pEnd;
    }
    else
    {
        while (pFirst != pLast)
        {
            RBNode_140820CD0* pNext = Next_14134D640(pFirst);
            sub_000000014134D970(pTree, pFirst);
            pFirst = pNext;
        }
    }
    return nOldCount - pTree->nCount;
}

struct Grow_000000014008DE20
{
    void** pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};
void sub_000000014008DE20(Grow_000000014008DE20* pThis, unsigned long long nCount);   // 0x000000014008DE20

struct Request_14134CAC0
{
    char pad0[0x90];
    bool bCancelled;                        // 0x90
};
struct RequestNode_14134CAC0 : RBNode_140820CD0
{
    unsigned long long nKey;                // 0x20
    Request_14134CAC0* pRequest;            // 0x28
};

struct Requests_14134CAC0
{
    char pad0[0x88];
    _RTL_CRITICAL_SECTION tLock;            // 0x88
    char padB0[8];
    RBTree_14134D970 tActive;               // 0xB8
    char padE0[0x108 - 0xE0];
    RBTree_14134D970 tPending;              // 0x108
    Grow_000000014008DE20 tCancelled;       // 0x130

    void sub_000000014134CAC0(unsigned long long nKey);
};

// Cancels a request by its key: flags the active one, drops it from the pending set and records the key.
// 0x000000014134CAC0
void Requests_14134CAC0::sub_000000014134CAC0(unsigned long long nKey)
{
    EnterCriticalSection(&tLock);
    RBNode_140820CD0* pEnd = reinterpret_cast<RBNode_140820CD0*>(&tActive);
    RBNode_140820CD0* pBest = pEnd;
    for (RBNode_140820CD0* p = tActive.pRoot; p; ) {
        if (static_cast<RequestNode_14134CAC0*>(p)->nKey >= nKey) {
            pBest = p;
            p = p->pLeft;
        } else {
            p = p->pRight;
        }
    }
    if (pBest != pEnd && !(nKey < static_cast<RequestNode_14134CAC0*>(pBest)->nKey)) {
        Request_14134CAC0* pRequest = static_cast<RequestNode_14134CAC0*>(pBest)->pRequest;
        if (pRequest)
            pRequest->bCancelled = true;
    }
    sub_000000014134D640(&tPending, nKey);
    Grow_000000014008DE20* pList = &tCancelled;
    if (pList->nSize == pList->nCapacity)
        sub_000000014008DE20(pList, pList->nCapacity + 1);
    pList->pData[pList->nSize] = reinterpret_cast<void*>(nKey);
    ++pList->nSize;
    LeaveCriticalSection(&tLock);
}
