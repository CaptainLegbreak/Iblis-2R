// 0x0000000140933050  recursive tree erase: frees each node's subtree, runs the value's destructor
// (its string member, then the base destructor) and returns the node to the default allocator.

struct IAllocator_140933050
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);   // 0x20
};
IAllocator_140933050* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_00000001417619D8[];   // 0x00000001417619D8

struct String_140933050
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

struct Value_140933050
{
    const void* pVtbl;                  // 0x00
    char pad0x08[0x140];
    String_140933050 tName;             // 0x148
};

struct Node_140933050
{
    void* pUnused;                      // 0x00
    Node_140933050* pLeft;              // 0x08
    Node_140933050* pRight;             // 0x10
    char pad0x18[0x10];
    Value_140933050 tValue;             // 0x28
};

void sub_00000001409B4C60(Value_140933050* pValue);   // 0x00000001409B4C60

inline void DestroyValue_140933050(Value_140933050* pValue)
{
    pValue->pVtbl = g_00000001417619D8;
    pValue->tName.Release();
    sub_00000001409B4C60(pValue);
}

inline void DestroyNode_140933050(Node_140933050* pNode)
{
    DestroyValue_140933050(&pNode->tValue);
    sub_0000000140BB4BD0()->Free(pNode);
}

// 0x0000000140933050
void sub_0000000140933050(void* pTree, Node_140933050* pNode)
{
    while (pNode != nullptr)
    {
        sub_0000000140933050(pTree, pNode->pLeft);
        Node_140933050* pNext = pNode->pRight;
        DestroyNode_140933050(pNode);
        pNode = pNext;
    }
}
