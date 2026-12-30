struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;                      // 0x00
    unsigned int dwHighDateTime;                     // 0x04
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F000

struct Node_1412E5DA0;
struct Iterator_1412E5DA0
{
    Node_1412E5DA0* pNode;                  // 0x00
    Node_1412E5DA0** ppBucket;              // 0x08
    Node_1412E5DA0** ppEnd;                 // 0x10

    Iterator_1412E5DA0(Node_1412E5DA0* node, Node_1412E5DA0** bucket, Node_1412E5DA0** end) : pNode(node), ppBucket(bucket), ppEnd(end) {}
    Iterator_1412E5DA0(Node_1412E5DA0** bucket, Node_1412E5DA0** end) : pNode(*bucket), ppBucket(bucket), ppEnd(end)
    {
        if (!pNode)
            SkipEmpty();
    }
    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
};
struct Map_1412E5DA0
{
    unsigned long long nBuckets;            // 0x00
    Node_1412E5DA0** ppBuckets;             // 0x08

    Iterator_1412E5DA0 begin() const
    {
        Node_1412E5DA0** const ppEnd = ppBuckets + nBuckets;
        if (ppBuckets)
        {
            Iterator_1412E5DA0 tFirst(ppBuckets, ppEnd);
            return tFirst;
        }
        return Iterator_1412E5DA0(nullptr, ppEnd, ppEnd);
    }
    Iterator_1412E5DA0 end() const
    {
        Node_1412E5DA0** const ppEnd = ppBuckets + nBuckets;
        return Iterator_1412E5DA0(nullptr, ppEnd, ppEnd);
    }
};
struct Retry_1412E5DA0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    Retry_1412E5DA0(void* a, void* b) : pFirst(a), pSecond(b) {}
};
struct Options_1412E5DA0
{
    char pad00[0x20];
    const char* pText;                      // 0x20
    unsigned long long nLength;             // 0x28
};
struct PingClient_1412E5DA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int GetMaxTasks();              // slot 10 (+0x50)

    char pad008[0x30];
    Options_1412E5DA0* pOptions;            // 0x038
    char pad040[0x90];
    char aFirst[0x18];                      // 0x0D0
    char aSecond[0x78];                     // 0x0E8
    Map_1412E5DA0 tPings;                   // 0x160
    char pad170[0x70];
    unsigned long long nTasks;              // 0x1E0
};
// A time in nanoseconds.
struct Time_1412E5DA0
{
    long long n;                            // 0x00
};
bool sub_00000001412E5F40(PingClient_1412E5DA0* pClient, Time_1412E5DA0 tNow);   // 0x00000001412E5F40
void* sub_00000001412E7F00(Iterator_1412E5DA0 tFirst, Iterator_1412E5DA0 tLast, Retry_1412E5DA0 tRetry);   // 0x00000001412E7F00

struct Ticks { long long n; };
inline Time_1412E5DA0 FromTicks(const Ticks& t)
{
    // non-original: a loop that runs once and does nothing; it keeps the multiplication behind the subtraction.
    for (int nOnce = 1; nOnce; --nOnce) {}
    return Time_1412E5DA0{t.n * 100};
}
inline Time_1412E5DA0 GetNow()
{
    D2FileTimeStrc tTime;
    g_0000000141C2D868(&tTime);
    union { D2FileTimeStrc tParts; unsigned long long n; } tValue;
    tValue.tParts.dwHighDateTime = tTime.dwHighDateTime;
    tValue.tParts.dwLowDateTime = tTime.dwLowDateTime;
    const unsigned long long nTicks = tValue.n - 0x19DB1DED53E8000;
    return FromTicks(Ticks{static_cast<long long>(nTicks)});
}
inline void* TryAgain(const Iterator_1412E5DA0& tFirst, const Iterator_1412E5DA0& tLast, const Retry_1412E5DA0& tDo) { return sub_00000001412E7F00(tFirst, tLast, tDo); }

// Starts pings up to the number that the client may have at once, then tries the ones that wait again.
// 0x00000001412E5DA0
void sub_00000001412E5DA0(PingClient_1412E5DA0* pClient)
{
    if (sub_000000014005F000(pClient->pOptions->pText, pClient->pOptions->nLength, "-btf", 0, 4) != 0xFFFFFFFFFFFFFFFFull)
        return;
    const Time_1412E5DA0 tNow = GetNow();
    const unsigned long long nFree = pClient->GetMaxTasks() - pClient->nTasks;
    for (unsigned long long i = 0; i < nFree; ++i)
    {
        if (!sub_00000001412E5F40(pClient, tNow))
            break;
    }
    TryAgain(pClient->tPings.begin(), pClient->tPings.end(), Retry_1412E5DA0(pClient->aSecond, pClient->aFirst));
}
