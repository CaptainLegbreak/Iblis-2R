struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Tree
{
    void* pRoot;
    char unk0x08[0x20];
    ~Tree();
};
void sub_00000001401046B0(Tree* pTree);   // 0x00000001401046B0
inline Tree::~Tree()
{
    sub_00000001401046B0(this);
}

struct EntryArray_1406C4F80
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;
    ~EntryArray_1406C4F80();
};
void sub_00000001406C4F80(EntryArray_1406C4F80* pArray);   // 0x00000001406C4F80
inline EntryArray_1406C4F80::~EntryArray_1406C4F80()
{
    sub_00000001406C4F80(this);
}

struct Element_0000000140CB9220
{
    char unk0x00[0x1E8];
};
void sub_0000000140CB9220(Element_0000000140CB9220* pFirst, Element_0000000140CB9220* pLast);   // 0x0000000140CB9220

struct ElementArray
{
    Element_0000000140CB9220* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~ElementArray()
    {
        sub_0000000140CB9220(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
};

struct Buffer
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Buffer()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Flag
{
    char unk0x00[0x02];
    bool bActive;               // 0x02

    ~Flag()
    {
        bActive = false;
    }
};

struct Object_0000000140CB8F20
{
    ElementArray tElements;     // 0x00
    EntryArray_1406C4F80 tEntries;  // 0x18
    Tree tTree;                 // 0x30
    Tree tTree2;                // 0x58
    Flag tFlag;                 // 0x80
    char unk0x83[0x1D];
    Buffer tBuffer;             // 0xA0
    ~Object_0000000140CB8F20();
};

// 0x0000000140CB8F20
Object_0000000140CB8F20::~Object_0000000140CB8F20()
{
}
