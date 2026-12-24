// 0x0000000140B9DAA0  takes the oldest value out of a lock-free queue: a linked list with a dummy node whose head and
// tail are {node, tag} pairs swapped with 16-byte compare-exchanges. Returns false when the queue is empty.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh,
                                                        long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Node_140B915F0
{
    Node_140B915F0* pNext;   // 0x00
};

struct __declspec(align(16)) Head_140B915F0
{
    Node_140B915F0* pTop;   // 0x00
    long long nTag;   // 0x08
};

void sub_0000000140B915F0(Head_140B915F0* pHead, Node_140B915F0* pNode);   // 0x0000000140B915F0

struct Object_140B99010;
void sub_0000000140B99010(Object_140B99010* pObject);   // 0x0000000140B99010

struct Value_140B9F3D0;
Value_140B9F3D0* sub_0000000140B9F3D0(Value_140B9F3D0* pTo, const Value_140B9F3D0* pFrom);   // 0x0000000140B9F3D0

struct Node_140B9DAA0;

struct Link_140B9DAA0
{
    Node_140B9DAA0* pNode;   // 0x00
    long long nTag;   // 0x08
};

struct Node_140B9DAA0
{
    __declspec(align(16)) Link_140B9DAA0 tNext;   // 0x00
    char aValue[0x60];   // 0x10
};

struct Queue_140B9DAA0
{
    __declspec(align(16)) Link_140B9DAA0 tTail;   // 0x00
    __declspec(align(16)) Link_140B9DAA0 tHead;   // 0x10
    char aPad20[0x10];   // 0x20
    Head_140B915F0 tFree;   // 0x30
};

inline Link_140B9DAA0 Load_140B9DAA0(Link_140B9DAA0* pLink)
{
    Link_140B9DAA0 tLink = {};
    _InterlockedCompareExchange128((long long volatile*)pLink, 0, 0, (long long*)&tLink.pNode);
    return tLink;
}

inline bool Swap_140B9DAA0(Link_140B9DAA0* pLink, Link_140B9DAA0& tExpected, Node_140B9DAA0* pNode, long long nTag)
{
    return _InterlockedCompareExchange128((long long volatile*)pLink, nTag, (long long)pNode, (long long*)&tExpected.pNode) != 0;
}

// 0x0000000140B9DAA0
bool sub_0000000140B9DAA0(Queue_140B9DAA0* pQueue, Value_140B9F3D0* pOut)
{
    for (;;)
    {
        Link_140B9DAA0 tHead = Load_140B9DAA0(&pQueue->tHead);
        Link_140B9DAA0 tOldHead = tHead;
        Link_140B9DAA0 tTail = Load_140B9DAA0(&pQueue->tTail);
        Link_140B9DAA0 tOldTail = tTail;
        Link_140B9DAA0 tNext = Load_140B9DAA0(&tHead.pNode->tNext);
        Link_140B9DAA0 tAgain = Load_140B9DAA0(&pQueue->tHead);
        if (tHead.nTag != tAgain.nTag || tHead.pNode != tAgain.pNode)
            continue;
        Node_140B9DAA0* pNext = tNext.pNode;
        if (tHead.pNode == tTail.pNode)
        {
            if (!pNext)
                return false;
            Swap_140B9DAA0(&pQueue->tTail, tOldTail, pNext, tTail.nTag + 1);
        }
        else
        {
            sub_0000000140B9F3D0(pOut, (const Value_140B9F3D0*)pNext->aValue);
            if (Swap_140B9DAA0(&pQueue->tHead, tOldHead, pNext, tHead.nTag + 1))
            {
                Node_140B9DAA0* pOld = tOldHead.pNode;
                sub_0000000140B99010((Object_140B99010*)pOld->aValue);
                if (pOld)
                    sub_0000000140B915F0(&pQueue->tFree, (Node_140B915F0*)pOld);
                return true;
            }
        }
    }
}
