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

// A console command: its name and what it does.
struct Command
{
    char pad00[0x28];
    String tName;                           // 0x28
    String tHelp;                           // 0x50
};
struct CommandNode
{
    CommandNode* pNext;                     // 0x00
    String tName;                           // 0x08
    const Command* pCommand;                // 0x30
};

// The commands in the order of their names: a red-black tree with a header node.
struct TreeNode
{
    TreeNode* pParent;                      // 0x00
    TreeNode* pLeft;                        // 0x08
    TreeNode* pRight;                       // 0x10
    bool bBlack;                            // 0x18
};
struct SetNode : TreeNode
{
    const Command* pCommand;                // 0x20
};
struct SetIterator
{
    TreeNode* pNode;                        // 0x00

    explicit SetIterator(TreeNode* p) : pNode(p) {}
    SetIterator& operator++()
    {
        TreeNode* p = pNode;
        if (p->pRight)
        {
            p = p->pRight;
            while (p->pLeft)
                p = p->pLeft;
        }
        else
        {
            TreeNode* pUp = p->pParent;
            while (p == pUp->pRight)
            {
                p = pUp;
                pUp = pUp->pParent;
            }
            if (p->pRight != pUp)
                p = pUp;
        }
        pNode = p;
        return *this;
    }
    bool operator!=(const SetIterator& t) const { return pNode != t.pNode; }
    const Command* const& operator*() const { return ((SetNode*)pNode)->pCommand; }
};
struct Inserted
{
    TreeNode* pNode;                        // 0x00
    bool bNew;                              // 0x08

    Inserted();
    Inserted(const Inserted& t);
};
struct Tree;
void sub_00000001401046B0(Tree* pTree);   // 0x00000001401046B0
struct CommandSet
{
    TreeNode tHeader;                       // 0x00  the root, the first and the last node
    unsigned long long nCount;              // 0x20

    CommandSet()
    {
        tHeader.pParent = nullptr;
        tHeader.pLeft = &tHeader;
        tHeader.pRight = &tHeader;
        tHeader.bBlack = false;
        nCount = 0;
    }
    ~CommandSet() { sub_00000001401046B0((Tree*)this); }
    Inserted Insert(const Command* const& pCommand);   // 0x000000014133AA00
    SetIterator begin() { return SetIterator(tHeader.pLeft); }
    SetIterator end() { return SetIterator(&tHeader); }
};
struct Console
{
    char pad00[0x8];
    Map<CommandNode> tCommands;             // 0x08

    void sub_000000014133A270(Shared<TableOutput> tOutput);
};
extern const Column g_0000000141D380F0[];   // 0x0000000141D380F0

// The console command that lists all commands with what they do.
// 0x000000014133A270
void Console::sub_000000014133A270(Shared<TableOutput> tOutput)
{
    {
        TableOutput* const pOutput = tOutput.p;
        const String tTitle("Help", 4);
        pOutput->Begin(tTitle, g_0000000141D380F0, 2);
    }
    CommandSet tSorted;
    for (const CommandNode& tNode : tCommands)
    {
        const Command* const pCommand = tNode.pCommand;
        tSorted.Insert(pCommand);
    }
    for (const Command* const& pCommand : tSorted)
    {
        Row tRow(tOutput);
        tRow.tText.tStream << pCommand->tName;
        tRow.Next();
        tRow.tText.tStream << pCommand->tHelp;
        tRow.Next();
    }
}
