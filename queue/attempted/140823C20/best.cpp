struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator_415AEB00* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// A tree node whose first member links it upward.
struct Node_140823C20
{
    Node_140823C20* pUp;                    // 0x00
};

struct Tree_140823C20
{
    Node_140823C20* pNode;                  // 0x00
};

void sub_0000000140BC4C30(Node_140823C20* pNode, Tree_140823C20* pTree);   // 0x0000000140BC4C30

struct Object_140823C20
{
    char pad00[0x18];
    Tree_140823C20 tTree;                   // 0x18
    char pad20[0x38 - 0x20];
    void* pBuffer;                          // 0x38
};

// Frees the object's buffer, removes the top node of its tree, then frees the object itself.
// 0x0000000140823C20
Object_140823C20* sub_0000000140823C20(Object_140823C20* pObject)
{
    sub_0000000140BB4BD0()->Free(pObject->pBuffer);
    if (Node_140823C20* pNode = pObject->tTree.pNode)
    {
        Node_140823C20* pUp = pNode->pUp;
        while (pUp)
        {
            Node_140823C20* pNext = pUp->pUp;
            if (pNext == pNode)
                break;
            pNode = pUp;
            pUp = pNext;
        }
        sub_0000000140BC4C30(pNode, &pObject->tTree);
    }
    GetAllocator()->Free(pObject);
    return pObject;
}
