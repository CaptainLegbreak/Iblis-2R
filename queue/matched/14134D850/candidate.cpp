union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The object a tagged slot holds, inline or on the heap.
struct Held_14134D850
{
    virtual void Destroy(unsigned int nFlags);
};

// A slot whose held object lives inline or, with the low bit set, on the heap.
struct Slot_14134D850
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aInline[0x20];                     // 0x08

    Held_14134D850* GetHeld() { return tTagged.bHeap ? (Held_14134D850*)(tTagged.nValue & ~1ull) : (Held_14134D850*)&tTagged; }
    ~Slot_14134D850()
    {
        Held_14134D850* pHeld = GetHeld();
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// A string whose capacity's top bit marks a buffer it does not own.
struct String_14134D850
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    ~String_14134D850()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->Free(pBuffer);
        }
    }
};

// A tree node: links, then a name and three held objects.
struct Node_14134D850
{
    char unk00[0x08];
    Node_14134D850* pRight;                 // 0x08
    Node_14134D850* pLeft;                  // 0x10
    char unk18[0x10];
    String_14134D850 tName;                 // 0x28
    char unk50[0x08];
    Slot_14134D850 t58;                     // 0x58
    Slot_14134D850 t80;                     // 0x80
    Slot_14134D850 tA8;                     // 0xA8
};

// Frees a subtree: the right side recursively, then walks down the left side, destroying and freeing each node.
// 0x000000014134D850
void sub_000000014134D850(void* pTree, Node_14134D850* pNode)
{
    while (pNode)
    {
        sub_000000014134D850(pTree, pNode->pRight);
        Node_14134D850* pNext = pNode->pLeft;
        pNode->~Node_14134D850();
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        pAllocator->Free(pNode);
        pNode = pNext;
    }
}
