struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_00000001417619D8[];   // 0x00000001417619D8

struct String_140933050
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~String_140933050()
    {
        nSize = 0;
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
};
// The base of the node's value.
struct Object_1409B4C60
{
    const void* pVtbl;                      // 0x00
    char aUnknown08[0x140];

    ~Object_1409B4C60();                    // 0x00000001409B4C60
};
struct Value_140933050 : Object_1409B4C60
{
    String_140933050 tName;                       // 0x08 + 0x140

    ~Value_140933050() { pVtbl = g_00000001417619D8; }
};
struct Node_140933050
{
    void* pUnused;                          // 0x00
    Node_140933050* pLeft;                        // 0x08
    Node_140933050* pRight;                       // 0x10
    char aUnknown18[0x10];
    Value_140933050 tValue;                       // 0x28
};

// Frees a subtree: the left side first, then the node's own value and memory, then on to the right.
// 0x0000000140933050
void sub_0000000140933050(void* pTree, Node_140933050* pNode)
{
    while (pNode != nullptr)
    {
        sub_0000000140933050(pTree, pNode->pLeft);
        Node_140933050* pNext = pNode->pRight;
        pNode->tValue.~Value_140933050();
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}


