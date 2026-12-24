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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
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
struct StringBuffer : StreamBuffer   // vtable 0x0000000141645A68
{
    explicit StringBuffer(int nOpenMode) : nMode(nOpenMode) {}
    ~StringBuffer();   // 0x00000001402DD0C0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD430

    String tText;   // 0x38
    int nMode;      // 0x60
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x00000001402D97C0

    void Init(StreamBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer* pBuffer;   // 0x08
    int nState;              // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct OutStream : virtual IosBase   // vtable 0x0000000141645B18
{
    explicit OutStream(StreamBuffer* p) { Init(p); }
    ~OutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD600
};
struct __declspec(novtable) StringStream : OutStream   // vtable 0x00000001416A5050
{
    ~StringStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C04BB0

    StringBuffer tBuffer;   // 0x08
};
// The stream as a local: a wrapper's constructor stands for the stream's own, whose hidden "most derived" argument the link dropped.
struct TextStream
{
    StringStream tStream;

    TextStream();   // 0x0000000140C04AF0
};
struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770
inline OutStream& operator<<(OutStream& tStream, const String& tText)
{
    return *(OutStream*)sub_00000001402DD770((sub_00000001402DD770_Stream*)&tStream, tText.pData, tText.nSize);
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
    void Next();   // 0x00000001412B3CB0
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

struct TextFields
{
    TextFields(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
};
inline OutStream& operator<<(OutStream& tStream, const TextFields& tText)
{
    return *(OutStream*)sub_00000001402DD770((sub_00000001402DD770_Stream*)&tStream, tText.pData, tText.nSize);
}
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
extern const char g_000000014162BE50[5];   // 0x000000014162BE50
extern const char g_000000014167D760[5];   // 0x000000014167D760
struct OutStream_1402DD390;
OutStream_1402DD390* sub_00000001402DD390(OutStream_1402DD390* pStream, unsigned long long nValue);   // 0x00000001402DD390

// A string made from a literal; an array of them is destroyed through the string's own destructor.
struct LevelName : TextFields
{
    template <unsigned long long N>
    LevelName(const char (&szText)[N]) : TextFields(szText, szText[0] ? N - 1 : 0) {}
    ~LevelName();   // 0x000000014005CC00
};

// The state a log source keeps for its channel.
struct Channel_1412A43A0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0x0A8
    char pad0AC[0x179 - 0xAC];
    unsigned char nLevel;                   // 0x179
};
struct Source_1412A43A0
{
    char pad00[0x28];
    Channel_1412A43A0* pChannel;            // 0x28
    char pad30[0x08];
    unsigned long long aCounts[6];          // 0x38

    unsigned char Level() const
    {
        if (pChannel && (bool)((pChannel->nFlags >> 4) & 1) && g_0000000141DCE268)
            GetCurrentThreadId();
        return pChannel->nLevel;
    }
};
struct Node_1412A43A0
{
    Node_1412A43A0* pNext;                  // 0x00
    String tName;                           // 0x08
    Source_1412A43A0* pSource;              // 0x30
};
struct Owner_1412A43A0
{
    char pad00[0x18];
    Map<Node_1412A43A0> tMap;               // 0x18
};
extern const Column g_0000000141C48EA8[];   // 0x0000000141C48EA8

// The console command that lists the log sources: the level of each and how many messages of every level it had.
// 0x00000001412A43A0
void sub_00000001412A43A0(Owner_1412A43A0* pOwner, void* p2, void* p3, Shared<TableOutput> tOutput)
{
    const LevelName aLevels[6] = { g_000000014162BE50, "Fail", "Warn", "Note", g_000000014167D760, "Debug" };
    {
        TableOutput* const pOutput = tOutput.p;
        const String tTitle("Log Sources", 11);
        pOutput->Begin(tTitle, g_0000000141C48EA8, 7);
    }
    for (const Node_1412A43A0& tNode : pOwner->tMap)
    {
        Row tRow(tOutput);
        tRow.tText.tStream << tNode.tName;
        tRow.Next();
        tRow.tText.tStream << aLevels[tNode.pSource->Level()];
        tRow.Next();
        for (const unsigned long long& nCount : tNode.pSource->aCounts)
        {
            sub_00000001402DD390((OutStream_1402DD390*)&tRow.tText.tStream, nCount);
            tRow.Next();
        }
    }
}
