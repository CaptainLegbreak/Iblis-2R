struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_00000001416743D0[];   // 0x00000001416743D0

struct String_1408C1710
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Free()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
    ~String_1408C1710()
    {
        nSize = 0;
        Free();
    }
};
// The base of the node's value.
struct Object_140942010
{
    const void* pVtbl;                      // 0x00
    char aUnknown08[0x148];

    ~Object_140942010();                    // 0x0000000140942010
};
struct Value_1408C1710 : Object_140942010
{
    String_1408C1710 tName;                       // 0x08 + 0x148

    ~Value_1408C1710() { pVtbl = g_00000001416743D0; }
};
struct Node_1408C1710
{
    void* pUnused;                          // 0x00
    Node_1408C1710* pLeft;                        // 0x08
    Node_1408C1710* pRight;                       // 0x10
    char aUnknown18[0x10];
    Value_1408C1710 tValue;                       // 0x28
};

// Frees a subtree: the left side first, then the node's own value and memory, then on to the right.
// 0x00000001408C1710
void sub_00000001408C1710(void* pTree, Node_1408C1710* pNode)
{
    while (pNode != nullptr)
    {
        sub_00000001408C1710(pTree, pNode->pLeft);
        Node_1408C1710* pNext = pNode->pRight;
        pNode->~Node_1408C1710();
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}



