// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
__forceinline unsigned long long HashText(const void* p, unsigned long long n) { return sub_000000014005F960((const void*)p, n); }
struct Node_140C2E2D0;
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60
struct Message_1413A0650;
void sub_00000001413A0650(Message_1413A0650* pMessage);   // 0x00000001413A0650

struct Text
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative when the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline ~Text()
    {
        if (nCapacity >= 0)
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Samples
{
    const int* pData;                       // 0x00
    int nSize;                              // 0x08

    __forceinline int size() const { return nSize; }
    __forceinline const int* begin() const { return pData; }
    __forceinline const int* end() const { return &pData[nSize]; }
};
// How long a server took to answer.
struct Latency
{
    void* pVtbl;                            // 0x00
    char a08[0x28];
    unsigned int nHasBits;                  // 0x30
    char a34[0x1C];
    Samples tSamples;                       // 0x50
    unsigned int nAverage;                  // 0x60
    char a64[4];

    __forceinline ~Latency() { sub_00000001413A0650((Message_1413A0650*)this); }
    __forceinline const Samples& GetSamples() const { return tSamples; }
    __forceinline void SetAverage(unsigned int n)
    {
        nHasBits |= 0x10;
        nAverage = n;
    }
};
struct Node
{
    Node* pNext;                            // 0x00
    Text tName;                             // 0x08
    Latency tValue;                         // 0x30
};
template <class T, class U> __forceinline U Sum(T p, const T pEnd, U n)
{
    for (; p != pEnd; ++p)
        n = n + *p;
    return n;
}
struct Iterator_1400845E0
{
    Node* pNode;                            // 0x00
    void* pBucket;                          // 0x08
    void* pEnd;                             // 0x10
};
struct Key_1400845E0;
struct Map
{
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_1400845E0 Find(const Key_1400845E0& tKey) const;   // 0x00000001400845E0
    __forceinline void Erase(const Text& tKey)
    {
        if (Node** const ppData = ppBuckets)
        {
            const unsigned long long nHash = HashText(tKey.pData, tKey.nSize);
            const unsigned long long nIndex = nHash & (nBuckets - 1);
            Node** const ppLink = (Node**)sub_0000000140064A60(nIndex, (Node_140C2E2D0**)&ppData[nIndex], (const String_140C2E2D0*)&tKey);
            if (Node* const pNode = *ppLink)
            {
                Node* const pNext = pNode->pNext;
                pNode->~Node();
                sub_0000000140B3AC60()->Free(pNode);
                *ppLink = pNext;
                --nCount;
            }
        }
    }
};
struct ISink
{
    virtual void Slot0(); virtual void Slot1();
    virtual void Report(const Latency& tLatency);
};
struct Pinger
{
    char a00[0x28];
    ISink* pSink;                           // 0x028
    char a30[0x178 - 0x30];
    Map tLatencies;                         // 0x178

    void Finish(const Text& tName);
};

// A server's samples are all there: reports their average and forgets them.
// 0x00000001412E7410
void Pinger::Finish(const Text& tName)
{
    const Iterator_1400845E0 it = tLatencies.Find((const Key_1400845E0&)tName);
    Node* const pNode = it.pNode;
    if (!pNode  ||  pNode->tValue.GetSamples().size() <= 0)
        return;
    const unsigned int nAverage = Sum(pNode->tValue.GetSamples().begin(), pNode->tValue.GetSamples().end(), 0u) / pNode->tValue.GetSamples().size();
    Latency& tLatency = pNode->tValue;
    tLatency.SetAverage(nAverage);
    pSink->Report(tLatency);
    tLatencies.Erase(tName);
}
