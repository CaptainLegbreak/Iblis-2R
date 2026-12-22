union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Item_140C23BA0
{
    char pad00[0x18];
    int nState;                             // 0x18
};

struct Node_140C23BA0
{
    Node_140C23BA0* pNext;                          // 0x00
    unsigned long long nKey;                // 0x08
    Item_140C23BA0* pItem;                          // 0x10
    void* pItemControl;                     // 0x18
    unsigned long long nInterval;           // 0x20  nanoseconds
    unsigned long long nNextTime;           // 0x28
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_140C23BA0
{
    Node_140C23BA0* pNode;
    Node_140C23BA0** ppBucket;
    Node_140C23BA0** ppEnd;

    Iterator_140C23BA0(Node_140C23BA0* p, Node_140C23BA0** ppFirst, Node_140C23BA0** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
    void Next()
    {
        if (pNode > (Node_140C23BA0*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_140C23BA0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140C23BA0** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_140C23BA0 First()
    {
        Iterator_140C23BA0 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (!it.pNode)
            it.SkipEmpty();
        return it;
    }
    template <class F> __forceinline void ForEach(const F& f)
    {
        if (ppBuckets)
        {
            for (Iterator_140C23BA0 it = First(); it.pNode; it.Next())
                f(*it.pNode);
        }
    }
};

struct Sender_140C23BA0;
struct Queue_140C23BA0;
struct Object_140C23BA0;
void sub_0000000140C23CC0(Object_140C23BA0* pThis);   // 0x0000000140C23CC0
void sub_0000000140C266B0(Sender_140C23BA0* pSender, Item_140C23BA0** ppItem);   // 0x0000000140C266B0
void sub_0000000140C3B040(Queue_140C23BA0* pQueue);   // 0x0000000140C3B040
void sub_0000000140C3B2A0(Queue_140C23BA0* pQueue);   // 0x0000000140C3B2A0

struct Object_140C23BA0
{
    char pad0000[0x260];
    char aQueue[0xEE20 - 0x260];            // 0x260
    char aSender[0xEEF8 - 0xEE20];          // 0xEE20
    Map_140C23BA0 tTimers;                          // 0xEEF8

    __forceinline void RunTimers(unsigned long long nNow)
    {
        if (!tTimers.ppBuckets)
            return;
        for (Iterator_140C23BA0 it = tTimers.First(); it.pNode; it.Next())
        {
            if (nNow >= it.pNode->nNextTime && it.pNode->pItem->nState == 3)
            {
                sub_0000000140C266B0((Sender_140C23BA0*)aSender, &it.pNode->pItem);
                it.pNode->nNextTime += it.pNode->nInterval;
            }
        }
    }
    __forceinline void RunMap(Map_140C23BA0& tMap, unsigned long long nNow)
    {
        for (Iterator_140C23BA0 it = tMap.First(); it.pNode; it.Next())
        {
            if (nNow >= it.pNode->nNextTime && it.pNode->pItem->nState == 3)
            {
                sub_0000000140C266B0((Sender_140C23BA0*)aSender, &it.pNode->pItem);
                it.pNode->nNextTime += it.pNode->nInterval;
            }
        }
    }
    __forceinline void RunMap2(Map_140C23BA0& tMap, unsigned long long nNow)
    {
        if (!tMap.ppBuckets)
            return;
        for (Iterator_140C23BA0 it = tMap.First(); it.pNode; it.Next())
        {
            if (nNow >= it.pNode->nNextTime && it.pNode->pItem->nState == 3)
            {
                sub_0000000140C266B0((Sender_140C23BA0*)aSender, &it.pNode->pItem);
                it.pNode->nNextTime += it.pNode->nInterval;
            }
        }
    }

    void sub_0000000140C23BA0();
};

// Runs every timer in state 3 that is due and moves it on by its interval, then drains the queue.
// 0x0000000140C23BA0
void Object_140C23BA0::sub_0000000140C23BA0()
{
    sub_0000000140C23CC0(this);
    unsigned long long nNow = TIME_GetNanoseconds();
    tTimers.ForEach([this, nNow](Node_140C23BA0& t)
    {
        if (nNow >= t.nNextTime && t.pItem->nState == 3)
        {
            sub_0000000140C266B0((Sender_140C23BA0*)aSender, &t.pItem);
            t.nNextTime += t.nInterval;
        }
    });
    sub_0000000140C3B040((Queue_140C23BA0*)aQueue);
    sub_0000000140C3B2A0((Queue_140C23BA0*)aQueue);
}
