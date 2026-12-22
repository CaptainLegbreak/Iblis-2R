struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_140C1A010 { char aData[0xA0]; };
void sub_0000000140C1A010(Entry_140C1A010* pFirst, Entry_140C1A010* pLast);   // 0x0000000140C1A010

struct Entries_140C11570
{
    Entry_140C1A010* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set when the storage is not owned

    ~Entries_140C11570()
    {
        sub_0000000140C1A010(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Record;
struct Iterator
{
    Record* data;
    unsigned long long index;
};
void sub_0000000140C1B5F0(void*, const Iterator* first, const Iterator* last);   // 0x0000000140C1B5F0

// A ring of 21 records of 0x58 bytes, after its first and last index.
struct Ring_140C11570
{
    unsigned long long nFirst;              // 0x00
    unsigned long long nLast;               // 0x08
    char aRecords[0x738];                  // 0x10

    Iterator Begin() { Iterator it; it.data = (Record*)this; it.index = nFirst; return it; }
    Iterator End() { Iterator it; it.data = (Record*)this; it.index = nLast; return it; }
    static void Destroy(Ring_140C11570* pRing, Iterator tFirst, Iterator tLast) { Iterator b = tLast; Iterator a = tFirst; sub_0000000140C1B5F0(pRing, &a, &b); }
    ~Ring_140C11570() { Destroy(this, Begin(), End()); }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Callable_140C11570
{
    virtual void Destroy(int nFlags);
};
struct Function_140C11570
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aBuffer[0x20];

    Callable_140C11570* Get() { return (Callable_140C11570*)(tTagged.bHeap ? (void*)(tTagged.nValue & ~1ull) : (void*)this); }
    ~Function_140C11570()
    {
        if (Callable_140C11570* pCallable = Get())
        {
            pCallable->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Tree_140C17E10;
void sub_0000000140C17E10(Tree_140C17E10* pTree);   // 0x0000000140C17E10
struct Values_140C11570
{
    void* pRoot;                            // 0x00
    char aRest[0x20];
    ~Values_140C11570() { sub_0000000140C17E10((Tree_140C17E10*)this); }
};
struct Node_140C17FD0;
void sub_0000000140C17FD0(void* pTree, Node_140C17FD0* pNode);   // 0x0000000140C17FD0
struct Messages_140C11570
{
    Node_140C17FD0* pRoot;                  // 0x00
    char aRest[0x20];
    ~Messages_140C11570() { sub_0000000140C17FD0(this, pRoot); }
};
struct Object_0000000140C18100
{
    void* p00;
    Object_0000000140C18100* pRight;        // 0x08
    Object_0000000140C18100* pLeft;         // 0x10
};
void sub_0000000140C180B0(void* pTree, Object_0000000140C18100* pNode);   // 0x0000000140C180B0
void sub_0000000140C18100(void* pAllocator, Object_0000000140C18100* pNode);   // 0x0000000140C18100
struct Objects_140C11570
{
    Object_0000000140C18100* pRoot;         // 0x00
    char aRest[0x20];
    ~Objects_140C11570()
    {
        Object_0000000140C18100* pNode = pRoot;
        while (pNode)
        {
            sub_0000000140C180B0(this, pNode->pRight);
            Object_0000000140C18100* pNext = pNode->pLeft;
            sub_0000000140C18100(nullptr, pNode);
            pNode = pNext;
        }
    }
};

struct Owner_140C11570
{
    char unk0x00[8];                        // 0x00
    Objects_140C11570 tObjects;             // 0x08
    Messages_140C11570 tMessages30;         // 0x30
    Messages_140C11570 tMessages58;         // 0x58
    char unk0x80[8];                        // 0x80
    Values_140C11570 tValues;               // 0x88
    Function_140C11570 tFunction;           // 0xB0
    Ring_140C11570 tRing;                   // 0xD8
    Entries_140C11570 tEntries;             // 0x820

    ~Owner_140C11570();
};

// 0x0000000140C11570
Owner_140C11570::~Owner_140C11570()
{
}
