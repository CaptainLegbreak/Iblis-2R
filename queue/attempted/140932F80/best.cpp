// 0x0000000140932F80  recursive tree erase: frees each node's subtree, runs the value's destructor
// (its string member, then the base destructor) and returns the node to the default allocator.

struct IAllocator_140932F80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);   // 0x20
};
IAllocator_140932F80* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_00000001417615F8[];   // 0x00000001417615F8

struct String_140932F80
{
    char* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
    void Release()
    {
        nSize = 0;
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
        pData = nullptr;
    }
};

struct Value_140932F80
{
    const void* pVtbl;                  // 0x00
    char pad0x08[0x148];
    String_140932F80 tName;             // 0x150
};

struct Node_140932F80
{
    void* pUnused;                      // 0x00
    Node_140932F80* pLeft;              // 0x08
    Node_140932F80* pRight;             // 0x10
    char pad0x18[0x10];
    Value_140932F80 tValue;             // 0x28
};

void sub_00000001409B4C60(Value_140932F80* pValue);   // 0x00000001409B4C60

inline void DestroyValue_140932F80(Value_140932F80* pValue)
{
    pValue->pVtbl = g_00000001417615F8;
    pValue->tName.Release();
    sub_00000001409B4C60(pValue);
}

inline void DestroyNode_140932F80(Node_140932F80* pNode)
{
    DestroyValue_140932F80(&pNode->tValue);
    sub_0000000140BB4BD0()->Free(pNode);
}

// 0x0000000140932F80
void sub_0000000140932F80(void* pTree, Node_140932F80* pNode)
{
    while (pNode != nullptr)
    {
        sub_0000000140932F80(pTree, pNode->pLeft);
        Node_140932F80* pNext = pNode->pRight;
        DestroyNode_140932F80(pNode);
        pNode = pNext;
    }
}
