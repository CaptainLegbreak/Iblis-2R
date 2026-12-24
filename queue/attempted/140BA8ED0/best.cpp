union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Item_140BA8ED0
{
    char pad00[0x18];
    int nState;                             // 0x18
};

struct Node_140BA8ED0
{
    Node_140BA8ED0* pNext;                          // 0x00
    unsigned long long nKey;                // 0x08
    Item_140BA8ED0* pItem;                          // 0x10
    void* pItemControl;                     // 0x18
    unsigned long long nInterval;           // 0x20  nanoseconds
    unsigned long long nNextTime;           // 0x28
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_140BA8ED0
{
    Node_140BA8ED0* pNode;
    Node_140BA8ED0** ppBucket;
    Node_140BA8ED0** ppEnd;

    Iterator_140BA8ED0(Node_140BA8ED0* p, Node_140BA8ED0** ppFirst, Node_140BA8ED0** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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
        if (pNode > (Node_140BA8ED0*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_140BA8ED0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140BA8ED0** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_140BA8ED0 First()
    {
        Iterator_140BA8ED0 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (!it.pNode)
            it.SkipEmpty();
        return it;
    }
    template <class F> __forceinline void ForEach(const F& f)
    {
        if (ppBuckets)
        {
            for (Iterator_140BA8ED0 it = First(); it.pNode; it.Next())
                f(*it.pNode);
        }
    }
};

struct Sender_140BA8ED0;
struct Queue_140BA8ED0;
struct Object_140BA8ED0;
void sub_0000000140BA8FF0(Object_140BA8ED0* pThis);   // 0x0000000140BA8FF0
void sub_0000000140BABA10(Sender_140BA8ED0* pSender, Item_140BA8ED0** ppItem);   // 0x0000000140BABA10
void sub_0000000140BC0010(Queue_140BA8ED0* pQueue);   // 0x0000000140BC0010
void sub_0000000140BC0270(Queue_140BA8ED0* pQueue);   // 0x0000000140BC0270

struct Object_140BA8ED0
{
    char pad0000[0x260];
    char aQueue[0xEE20 - 0x260];            // 0x260
    char aSender[0xEEF8 - 0xEE20];          // 0xEE20
    Map_140BA8ED0 tTimers;                          // 0xEEF8

    __forceinline void RunTimers(unsigned long long nNow)
    {
        if (!tTimers.ppBuckets)
            return;
        for (Iterator_140BA8ED0 it = tTimers.First(); it.pNode; it.Next())
        {
            if (nNow >= it.pNode->nNextTime && it.pNode->pItem->nState == 3)
            {
                sub_0000000140BABA10((Sender_140BA8ED0*)aSender, &it.pNode->pItem);
                it.pNode->nNextTime += it.pNode->nInterval;
            }
        }
    }
    __forceinline void RunMap(Map_140BA8ED0& tMap, unsigned long long nNow)
    {
        for (Iterator_140BA8ED0 it = tMap.First(); it.pNode; it.Next())
        {
            if (nNow >= it.pNode->nNextTime && it.pNode->pItem->nState == 3)
            {
                sub_0000000140BABA10((Sender_140BA8ED0*)aSender, &it.pNode->pItem);
                it.pNode->nNextTime += it.pNode->nInterval;
            }
        }
    }
    __forceinline void RunMap2(Map_140BA8ED0& tMap, unsigned long long nNow)
    {
        if (!tMap.ppBuckets)
            return;
        for (Iterator_140BA8ED0 it = tMap.First(); it.pNode; it.Next())
        {
            if (nNow >= it.pNode->nNextTime && it.pNode->pItem->nState == 3)
            {
                sub_0000000140BABA10((Sender_140BA8ED0*)aSender, &it.pNode->pItem);
                it.pNode->nNextTime += it.pNode->nInterval;
            }
        }
    }

    void sub_0000000140BA8ED0();
};

// Runs every timer in state 3 that is due and moves it on by its interval, then drains the queue.
// 0x0000000140BA8ED0
void Object_140BA8ED0::sub_0000000140BA8ED0()
{
    sub_0000000140BA8FF0(this);
    unsigned long long nNow = TIME_GetNanoseconds();
    tTimers.ForEach([this, nNow](Node_140BA8ED0& t)
    {
        if (nNow >= t.nNextTime && t.pItem->nState == 3)
        {
            sub_0000000140BABA10((Sender_140BA8ED0*)aSender, &t.pItem);
            t.nNextTime += t.nInterval;
        }
    });
    sub_0000000140BC0010((Queue_140BA8ED0*)aQueue);
    sub_0000000140BC0270((Queue_140BA8ED0*)aQueue);
}
