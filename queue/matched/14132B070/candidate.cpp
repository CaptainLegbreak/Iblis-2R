#include <new>
#include <atomic>
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18
};
// The library's string stream: a stream with a virtual ios base over a buffer that writes into a string.
struct StreamBuffer
{
    StreamBuffer() : pGetStart(nullptr), pGet(nullptr), pGetEnd(nullptr), pPutStart(nullptr), pPut(nullptr), pPutEnd(nullptr) {}
    ~StreamBuffer() {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    char* pGetStart;    // 0x08
    char* pGet;         // 0x10
    char* pGetEnd;      // 0x18
    char* pPutStart;    // 0x20
    char* pPut;         // 0x28
    char* pPutEnd;      // 0x30
};
struct StringBuffer : StreamBuffer   // vtable 0x0000000141732118
{
    explicit StringBuffer(int nOpenMode) : nMode(nOpenMode) {}
    ~StringBuffer();   // 0x00000001403265B0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326920

    String tText;   // 0x38
    int nMode;      // 0x60
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x0000000140322CB0

    void Init(StreamBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer* pBuffer;   // 0x08
    int nState;              // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct OutStream : virtual IosBase   // vtable 0x0000000141732110
{
    explicit OutStream(StreamBuffer* p) { Init(p); }
    ~OutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326AF0
};
struct __declspec(novtable) StringStream : OutStream   // vtable 0x0000000141792910
{
    ~StringStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C804E0

    StringBuffer tBuffer;   // 0x08
};
// The stream as a local: a wrapper's constructor stands for the stream's own, whose hidden "most derived" argument the link dropped.
struct TextStream
{
    StringStream tStream;

    TextStream();   // 0x0000000140C80420
};
struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60
inline OutStream& operator<<(OutStream& tStream, const String& tText)
{
    return *(OutStream*)sub_0000000140326C60((sub_0000000140326C60_Stream*)&tStream, tText.pData, tText.nSize);
}

struct RefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<long> nUses;                             // 0x08
    std::atomic<long> nWeaks;                            // 0x0C

    bool AddUse()
    {
        long nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
        {
            if (nUses.compare_exchange_weak(nCount, nCount + 1))
                return true;
        }
        return false;
    }
    void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_add(-1) + -1 == 0)
                DeleteThis();
        }
    }
};
template <class T>
struct Shared
{
    T* p;                                   // 0x00
    RefCount* pRep;                         // 0x08

    Shared(const Shared& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    ~Shared()
    {
        if (pRep)
            pRep->Release();
    }
    T* operator->() const { return p; }
};

struct Column;
// Where a console command writes its table.
struct TableOutput
{
    virtual void Slot0();
    virtual void Begin(const String& tTitle, const Column* pColumns, unsigned int nColumns);   // slot 1
    virtual void Slot2();
    virtual void EndRow();                  // slot 3
};

// One row of the table: the cells are written into its stream, one after the other.
struct Row
{
    Shared<TableOutput> tOutput;            // 0x00
    TextStream tText;                       // 0x10

    Row(Shared<TableOutput> t) : tOutput(t) {}
    ~Row() { tOutput->EndRow(); }
    void Next();   // 0x000000014133A760
};

// A chained hash table.
template <class Node>
struct Iterator
{
    Node* pNode;                            // 0x00
    Node** ppBucket;                        // 0x08
    Node** ppEnd;                           // 0x10

    Iterator() : pNode(nullptr), ppBucket(nullptr), ppEnd(nullptr) {}
    Iterator(Node** ppFirst, Node** ppLast) : pNode(*ppFirst), ppBucket(ppFirst), ppEnd(ppLast)
    {
        if (!pNode)
            ++*this;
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
    Iterator& operator++()
    {
        if (pNode > (Node*)nullptr)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
    bool operator!=(const Iterator& t) const { return pNode != t.pNode; }
    Node& operator*() const { return *pNode; }
};
template <class Node>
struct Map
{
    unsigned long long nBuckets;            // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Iterator<Node> begin() const
    {
        if (!ppBuckets)
            return end();
        Iterator<Node> t(ppBuckets, ppBuckets + nBuckets);
        return t;
    }
    Iterator<Node> end() const { return Iterator<Node>(); }
};

struct Destination_14132B070
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool IsFlushed();
    char pad08[0x08];
    String tName;                           // 0x10
};
struct OutStream_141327A70;
OutStream_141327A70* sub_0000000141327A70(OutStream_141327A70* pStream, unsigned char nValue);   // 0x0000000141327A70
struct Node_14132B070
{
    Node_14132B070* pNext;                  // 0x00
    Destination_14132B070* pDestination;    // 0x08
};
struct Owner_14132B070
{
    char pad00[0x38];
    Map<Node_14132B070> tMap;           // 0x38
};
extern const Column g_0000000141D380D8[];   // 0x0000000141D380D8

// The console command that lists the log destinations and whether each one flushes.
// 0x000000014132B070
void sub_000000014132B070(Owner_14132B070* pOwner, void* p2, void* p3, Shared<TableOutput> tOutput)
{
    {
        TableOutput* const pOutput = tOutput.p;
        const String tTitle("Log Flush", 9);
        pOutput->Begin(tTitle, g_0000000141D380D8, 2);
    }
    for (const Node_14132B070& tNode : pOwner->tMap)
    {
        Row tRow(tOutput);
        tRow.tText.tStream << tNode.pDestination->tName;
        tRow.Next();
        sub_0000000141327A70((OutStream_141327A70*)&tRow.tText.tStream, tNode.pDestination->IsFlushed());
        tRow.Next();
    }
}
