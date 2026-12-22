struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_00000001417615F8[];   // 0x00000001417615F8

struct String_140932F80
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Free()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
    ~String_140932F80()
    {
        nSize = 0;
        Free();
    }
};
// The base of the node's value.
struct Object_1409B4C60
{
    const void* pVtbl;                      // 0x00
    char aUnknown08[0x148];

    ~Object_1409B4C60();                    // 0x00000001409B4C60
};
struct Value_140932F80 : Object_1409B4C60
{
    String_140932F80 tName;                       // 0x08 + 0x148

    ~Value_140932F80() { pVtbl = g_00000001417615F8; }
};
struct Node_140932F80
{
    void* pUnused;                          // 0x00
    Node_140932F80* pLeft;                        // 0x08
    Node_140932F80* pRight;                       // 0x10
    char aUnknown18[0x10];
    Value_140932F80 tValue;                       // 0x28
};

// Frees a subtree: the left side first, then the node's own value and memory, then on to the right.
// 0x0000000140932F80
void sub_0000000140932F80(void* pTree, Node_140932F80* pNode)
{
    while (pNode != nullptr)
    {
        sub_0000000140932F80(pTree, pNode->pLeft);
        Node_140932F80* pNext = pNode->pRight;
        pNode->~Node_140932F80();
        sub_0000000140BB4BD0()->Free(pNode);
        pNode = pNext;
    }
}



