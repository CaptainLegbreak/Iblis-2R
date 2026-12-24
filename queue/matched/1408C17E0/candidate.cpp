struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_0000000141674810[];   // 0x0000000141674810

struct String_1408C17E0
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~String_1408C17E0()
    {
        nSize = 0;
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};
// The base of the node's value.
struct Object_140942010
{
    const void* pVtbl;                      // 0x00
    char aUnknown08[0x140];

    ~Object_140942010();                    // 0x0000000140942010
};
struct Value_1408C17E0 : Object_140942010
{
    String_1408C17E0 tName;                       // 0x08 + 0x140

    ~Value_1408C17E0() { pVtbl = g_0000000141674810; }
};
struct Node_1408C17E0
{
    void* pUnused;                          // 0x00
    Node_1408C17E0* pLeft;                        // 0x08
    Node_1408C17E0* pRight;                       // 0x10
    char aUnknown18[0x10];
    Value_1408C17E0 tValue;                       // 0x28
};

// Frees a subtree: the left side first, then the node's own value and memory, then on to the right.
// 0x00000001408C17E0
void sub_00000001408C17E0(void* pTree, Node_1408C17E0* pNode)
{
    while (pNode != nullptr)
    {
        sub_00000001408C17E0(pTree, pNode->pLeft);
        Node_1408C17E0* pNext = pNode->pRight;
        pNode->tValue.~Value_1408C17E0();
        sub_0000000140B3AC60()->Free(pNode);
        pNode = pNext;
    }
}


