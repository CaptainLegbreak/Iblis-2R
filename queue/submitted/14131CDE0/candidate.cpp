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
    __declspec(noalias) String(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    String(const String& t) : String(t.pData, t.nSize) {}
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

    String GetText()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
        {
            tText.pData[nLength] = 0;
            tText.nSize = nLength;
        }
        return String(tText.pData, tText.nSize);
    }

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
extern const char g_0000000141792910[];   // 0x0000000141792910
struct __declspec(novtable) StringStream : OutStream   // vtable 0x0000000141792910
{
    // The stream's own vtable, which __declspec(novtable) leaves out here: the original stores it in the constructor only.
    __forceinline StringStream() : OutStream(&tBuffer), tBuffer(SetVtable()) {}
    __forceinline int SetVtable()
    {
        *(const void**)static_cast<IosBase*>(this) = g_0000000141792910;
        return 0x10;
    }
    ~StringStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C804E0

    StringBuffer tBuffer;   // 0x08
};
// The stream as a row's member: a wrapper's constructor stands for the stream's own, whose hidden "most derived" argument the link dropped.
struct TextStream
{
    union { StringStream tStream; };

    TextStream();   // 0x0000000140C80420
    ~TextStream() { tStream.~StringStream(); }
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
        if (pNode)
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

sub_0000000140326C60_Stream* sub_0000000140326CD0(sub_0000000140326C60_Stream* pThis, const char* pString);   // 0x0000000140326CD0
inline OutStream& operator<<(OutStream& tStream, const char* szText)
{
    return *(OutStream*)sub_0000000140326CD0((sub_0000000140326C60_Stream*)&tStream, szText);
}
struct Node_140CA9E50;
struct String_140CA9E50;
unsigned long long sub_0000000140064860(const void* pData, unsigned long long nSize);   // 0x0000000140064860
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

// A growing array of strings. __declspec(noalias) stands for what the original's linker knew: these three keep to their arguments.
struct Array_14005CE20;
__declspec(noalias) void sub_000000014005CCC0(Array_14005CE20* pArray, unsigned long long nRequired);   // 0x000000014005CCC0
struct StringArray
{
    String* pData;                          // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    StringArray() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    __declspec(noalias) ~StringArray();   // 0x000000014005CC30
    // The string may live in this array: it is found again by index after the storage grows.
    void PushBack(const String& tText)
    {
        const unsigned long long nIndex = &tText - pData;
        const unsigned long long nMax = nCapacity;
        if (nCount == nMax)
            sub_000000014005CCC0((Array_14005CE20*)this, nMax + 1);
        String* const pNew = &pData[nCount];
        if (nIndex < nCount)
            new (pNew) String(pData[nIndex]);
        else
            new (pNew) String(tText);
        ++nCount;
    }
    const String* begin() const { return pData; }
    const String* end() const { return pData + nCount; }
};

struct Variable;
struct ShowVariable
{
    Shared<TableOutput>& tOutput;           // 0x00

    void sub_000000014131D280(Variable* pVariable) const;   // 0x000000014131D280
};
struct NamedVariable
{
    NamedVariable* pNext;                   // 0x00
    String tName;                           // 0x08
    Variable* pVariable;                    // 0x30
};
struct Variables
{
    char pad00[0x80];
    Map<NamedVariable> tNames;              // 0x80

    NamedVariable* Find(const String& tName) const
    {
        NamedVariable** const ppBuckets = tNames.ppBuckets;
        if (!ppBuckets)
            return nullptr;
        const unsigned long long nIndex = sub_0000000140064860(tName.pData, tName.nSize) & (tNames.nBuckets - 1);
        // The 0: the callee never reads its first argument, and what the original passes is not known.
        return *(NamedVariable**)sub_0000000140069FB0(0, (Node_140CA9E50**)&ppBuckets[nIndex], (const String_140CA9E50*)&tName);
    }
};
// A name and a value from the command line.
struct Argument
{
    String tName;                           // 0x00
    String tValue;                          // 0x28
};
extern const Column g_0000000141D38060[];   // 0x0000000141D38060

// The console command that shows variables: those named on the command line, or all of them.
// 0x000000014131CDE0
void sub_000000014131CDE0(Variables* pVariables, const Argument* pArguments, unsigned long long nArguments, Shared<TableOutput> tOutput)
{
    StringArray tNames;
    for (unsigned long long i = 0; i < nArguments; ++i)
        tNames.PushBack(pArguments[i].tName);
    {
        const ShowVariable tShow = { tOutput };
        {
            TableOutput* const pOutput = tOutput.p;
            const String tTitle("VarInfo", 7);
            pOutput->Begin(tTitle, g_0000000141D38060, 7);
        }
        if (tNames.nCount == 0)
        {
            for (const NamedVariable& tNode : pVariables->tNames)
                tShow.sub_000000014131D280(tNode.pVariable);
        }
        else
        for (const String& tName : tNames)
        {
            NamedVariable* const pFound = pVariables->Find(tName);
            if (pFound)
                tShow.sub_000000014131D280(pFound->pVariable);
            else
            {
                Row tRow(tOutput);
                tRow.tText.tStream << tName;
                tRow.Next();
                tRow.tText.tStream << "*** Not Found ***";
                tRow.Next();
                tRow.tText.tStream << "";
                tRow.Next();
                tRow.tText.tStream << "";
                tRow.Next();
                tRow.tText.tStream << "";
                tRow.Next();
                tRow.tText.tStream << "";
                tRow.Next();
                tRow.tText.tStream << "";
                tRow.Next();
            }
        }
    }
}
