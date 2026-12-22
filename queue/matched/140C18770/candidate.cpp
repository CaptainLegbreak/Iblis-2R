// 0x0000000140C18770  takes the oldest value out of a lock-free queue: a linked list with a dummy node whose head and
// tail are {node, tag} pairs swapped with 16-byte compare-exchanges. Returns false when the queue is empty.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh,
                                                        long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Node_140C0C2C0
{
    Node_140C0C2C0* pNext;   // 0x00
};

struct __declspec(align(16)) Head_140C0C2C0
{
    Node_140C0C2C0* pTop;   // 0x00
    long long nTag;   // 0x08
};

void sub_0000000140C0C2C0(Head_140C0C2C0* pHead, Node_140C0C2C0* pNode);   // 0x0000000140C0C2C0

struct Object_140C13CD0;
void sub_0000000140C13CD0(Object_140C13CD0* pObject);   // 0x0000000140C13CD0

struct Value_140C1A0A0;
Value_140C1A0A0* sub_0000000140C1A0A0(Value_140C1A0A0* pTo, const Value_140C1A0A0* pFrom);   // 0x0000000140C1A0A0

struct Node_140C18770;

struct Link_140C18770
{
    Node_140C18770* pNode;   // 0x00
    long long nTag;   // 0x08
};

struct Node_140C18770
{
    __declspec(align(16)) Link_140C18770 tNext;   // 0x00
    char aValue[0x60];   // 0x10
};

struct Queue_140C18770
{
    __declspec(align(16)) Link_140C18770 tTail;   // 0x00
    __declspec(align(16)) Link_140C18770 tHead;   // 0x10
    char aPad20[0x10];   // 0x20
    Head_140C0C2C0 tFree;   // 0x30
};

inline Link_140C18770 Load_140C18770(Link_140C18770* pLink)
{
    Link_140C18770 tLink = {};
    _InterlockedCompareExchange128((long long volatile*)pLink, 0, 0, (long long*)&tLink.pNode);
    return tLink;
}

inline bool Swap_140C18770(Link_140C18770* pLink, Link_140C18770& tExpected, Node_140C18770* pNode, long long nTag)
{
    return _InterlockedCompareExchange128((long long volatile*)pLink, nTag, (long long)pNode, (long long*)&tExpected.pNode) != 0;
}

// 0x0000000140C18770
bool sub_0000000140C18770(Queue_140C18770* pQueue, Value_140C1A0A0* pOut)
{
    for (;;)
    {
        Link_140C18770 tHead = Load_140C18770(&pQueue->tHead);
        Link_140C18770 tOldHead = tHead;
        Link_140C18770 tTail = Load_140C18770(&pQueue->tTail);
        Link_140C18770 tOldTail = tTail;
        Link_140C18770 tNext = Load_140C18770(&tHead.pNode->tNext);
        Link_140C18770 tAgain = Load_140C18770(&pQueue->tHead);
        if (tHead.nTag != tAgain.nTag || tHead.pNode != tAgain.pNode)
            continue;
        Node_140C18770* pNext = tNext.pNode;
        if (tHead.pNode == tTail.pNode)
        {
            if (!pNext)
                return false;
            Swap_140C18770(&pQueue->tTail, tOldTail, pNext, tTail.nTag + 1);
        }
        else
        {
            sub_0000000140C1A0A0(pOut, (const Value_140C1A0A0*)pNext->aValue);
            if (Swap_140C18770(&pQueue->tHead, tOldHead, pNext, tHead.nTag + 1))
            {
                Node_140C18770* pOld = tOldHead.pNode;
                sub_0000000140C13CD0((Object_140C13CD0*)pOld->aValue);
                if (pOld)
                    sub_0000000140C0C2C0(&pQueue->tFree, (Node_140C0C2C0*)pOld);
                return true;
            }
        }
    }
}
