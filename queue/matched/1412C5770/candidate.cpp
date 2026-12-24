struct _RTL_CRITICAL_SECTION { void* a[5]; };
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION* p);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION* p);

struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};
struct RBTree_1412C6400
{
    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
struct MapNode_1412C60D0 : RBNode_1407AFBB0
{
    unsigned long long nKey;        // 0x20
};
RBNode_1407AFBB0* sub_00000001412C6400(RBTree_1412C6400* pTree, RBNode_1407AFBB0* pZ);   // 0x00000001412C6400

struct Node_1412C6240;
void sub_00000001412C6240(void* pTree, Node_1412C6240* pNode);   // 0x00000001412C6240

inline RBNode_1407AFBB0* Next_1412C60D0(RBNode_1407AFBB0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        RBNode_1407AFBB0* pParent = pNode->pParent;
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
// 0x00000001412C60D0
static __declspec(noinline) unsigned long long sub_00000001412C60D0(RBTree_1412C6400* pTree, const unsigned long long& nKey)
{
    RBNode_1407AFBB0* pEnd = (RBNode_1407AFBB0*)pTree;
    RBNode_1407AFBB0* pFirst;
    RBNode_1407AFBB0* pNode = pTree->pRoot;
    RBNode_1407AFBB0* pLast = pEnd;
    for (;;)
    {
        if (!pNode)
        {
            pFirst = pLast;
            break;
        }
        if (((MapNode_1412C60D0*)pNode)->nKey < nKey)
            pNode = pNode->pRight;
        else if (nKey < ((MapNode_1412C60D0*)pNode)->nKey)
        {
            pLast = pNode;
            pNode = pNode->pLeft;
        }
        else
        {
            pFirst = pNode;
            pLast = Next_1412C60D0(pNode);
            break;
        }
    }

    unsigned long long nOldCount = pTree->nCount;
    if (pFirst == pTree->pLeftmost && pLast == pEnd)
    {
        sub_00000001412C6240(pTree, (Node_1412C6240*)pTree->pRoot);
        pTree->pLeftmost = pEnd;
        pTree->pRoot = nullptr;
        pTree->nCount = 0;
        pTree->pRightmost = pEnd;
    }
    else
    {
        while (pFirst != pLast)
        {
            RBNode_1407AFBB0* pNext = Next_1412C60D0(pFirst);
            sub_00000001412C6400(pTree, pFirst);
            pFirst = pNext;
        }
    }
    return nOldCount - pTree->nCount;
}

struct Grow_00000001401F2980
{
    void** pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};
void sub_00000001401F2980(Grow_00000001401F2980* pThis, unsigned long long nCount);   // 0x00000001401F2980

struct Request_1412C5770
{
    char pad0[0x90];
    bool bCancelled;                        // 0x90
};
struct RequestNode_1412C5770 : RBNode_1407AFBB0
{
    unsigned long long nKey;                // 0x20
    Request_1412C5770* pRequest;            // 0x28
};

struct Requests_1412C5770
{
    char pad0[0x88];
    _RTL_CRITICAL_SECTION tLock;            // 0x88
    char padB0[8];
    RBTree_1412C6400 tActive;               // 0xB8
    char padE0[0x108 - 0xE0];
    RBTree_1412C6400 tPending;              // 0x108
    Grow_00000001401F2980 tCancelled;       // 0x130

    void sub_00000001412C5770(unsigned long long nKey);
};

// Cancels a request by its key: flags the active one, drops it from the pending set and records the key.
// 0x00000001412C5770
void Requests_1412C5770::sub_00000001412C5770(unsigned long long nKey)
{
    EnterCriticalSection(&tLock);
    RBNode_1407AFBB0* pEnd = reinterpret_cast<RBNode_1407AFBB0*>(&tActive);
    RBNode_1407AFBB0* pBest = pEnd;
    for (RBNode_1407AFBB0* p = tActive.pRoot; p; ) {
        if (static_cast<RequestNode_1412C5770*>(p)->nKey >= nKey) {
            pBest = p;
            p = p->pLeft;
        } else {
            p = p->pRight;
        }
    }
    if (pBest != pEnd && !(nKey < static_cast<RequestNode_1412C5770*>(pBest)->nKey)) {
        Request_1412C5770* pRequest = static_cast<RequestNode_1412C5770*>(pBest)->pRequest;
        if (pRequest)
            pRequest->bCancelled = true;
    }
    sub_00000001412C60D0(&tPending, nKey);
    Grow_00000001401F2980* pList = &tCancelled;
    if (pList->nSize == pList->nCapacity)
        sub_00000001401F2980(pList, pList->nCapacity + 1);
    pList->pData[pList->nSize] = reinterpret_cast<void*>(nKey);
    ++pList->nSize;
    LeaveCriticalSection(&tLock);
}
