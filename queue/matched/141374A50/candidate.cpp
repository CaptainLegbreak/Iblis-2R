// iblis: std:c++17
struct FileTime
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};
struct D2FileTimeStrc;
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40
bool sub_000000014135A490(void* pValue);   // 0x000000014135A490
struct Node;
struct Iterator
{
    Node* pNode;                            // 0x00
    Node** ppBucket;                        // 0x08
    Node** ppEnd;                           // 0x10

    __forceinline Iterator(Node* p, Node** pp, Node** ppLast) : pNode(p), ppBucket(pp), ppEnd(ppLast) {}
};
struct Jobs
{
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08

    __forceinline Iterator end() const { return Iterator(nullptr, ppBuckets + nBuckets, ppBuckets + nBuckets); }
    __forceinline Iterator begin() const
    {
        if (ppBuckets)
        {
            Iterator t(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
            if (!t.pNode)
            {
                for (++t.ppBucket; t.ppBucket < t.ppEnd; ++t.ppBucket)
                {
                    t.pNode = *t.ppBucket;
                    if (t.pNode)
                        break;
                }
            }
            return t;
        }
        return end();
    }
};
// What is done to every job.
struct Collect
{
    void* pDone;                            // 0x00
    void* pFailed;                          // 0x08
};
void sub_0000000141376B70(Iterator tFirst, Iterator tLast, Collect tCollect);   // 0x0000000141376B70
struct Worker
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual int GetWanted();
    char a08[0x30];                         // 0x08
    void* pStop;                            // 0x38
    char a40[0xC8 - 0x40];
    char aFailed[0x18];                     // 0xC8
    char aDone[0x78];                       // 0xE0
    Jobs tJobs;                             // 0x158
    char a168[0x1D8 - 0x168];
    unsigned long long nRunning;            // 0x1D8

    bool sub_0000000141374BC0(long long nNow);   // 0x0000000141374BC0
    void Tick();
};
// A time in nanoseconds since 1970.
struct Nanoseconds
{
    long long n;
};
__forceinline Nanoseconds Now()
{
    FileTime tTime;
    g_0000000141D1CA40((D2FileTimeStrc*)&tTime);
    union { struct { unsigned int nLow, nHigh; }; unsigned long long n; } tValue;
    tValue.nHigh = tTime.nHigh;
    tValue.nLow = tTime.nLow;
    const unsigned long long nNanos = (tValue.n - 0x19DB1DED53E8000ull) * 100;
    return Nanoseconds{ (long long)nNanos };
}

// Starts as many jobs as are wanted and don't run yet, and collects those that are through.
// 0x0000000141374A50
void Worker::Tick()
{
    if (sub_000000014135A490(pStop))
        return;
    const Nanoseconds tNow = Now();
    const unsigned long long nMissing = GetWanted() - nRunning;
    for (unsigned long long i = 0; i < nMissing; ++i)
    {
        if (!sub_0000000141374BC0(tNow.n))
            break;
    }
    sub_0000000141376B70(tJobs.begin(), tJobs.end(), Collect{ aDone, aFailed });
}
