struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Tree
{
    void* pRoot;
    char unk0x08[0x20];
    ~Tree();
};
void sub_00000001400E8000(Tree* pTree);   // 0x00000001400E8000
inline Tree::~Tree()
{
    sub_00000001400E8000(this);
}

struct EntryArray_1406556A0
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;
    ~EntryArray_1406556A0();
};
void sub_00000001406556A0(EntryArray_1406556A0* pArray);   // 0x00000001406556A0
inline EntryArray_1406556A0::~EntryArray_1406556A0()
{
    sub_00000001406556A0(this);
}

struct Element_0000000140C3DFE0
{
    char unk0x00[0x1E8];
};
void sub_0000000140C3DFE0(Element_0000000140C3DFE0* pFirst, Element_0000000140C3DFE0* pLast);   // 0x0000000140C3DFE0

struct ElementArray
{
    Element_0000000140C3DFE0* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~ElementArray()
    {
        sub_0000000140C3DFE0(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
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
            sub_0000000140B3AC60()->Free(p);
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

struct Object_0000000140C3DCE0
{
    ElementArray tElements;     // 0x00
    EntryArray_1406556A0 tEntries;  // 0x18
    Tree tTree;                 // 0x30
    Tree tTree2;                // 0x58
    Flag tFlag;                 // 0x80
    char unk0x83[0x1D];
    Buffer tBuffer;             // 0xA0
    ~Object_0000000140C3DCE0();
};

// 0x0000000140C3DCE0
Object_0000000140C3DCE0::~Object_0000000140C3DCE0()
{
}
