// Destroys a node (0x1411C8210 with 0) and frees it through its owner's allocator (+0x00, virtual at +0x20).
// Written from the disassembly.

struct sub_00000001411C9410_Allocator
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03();
    virtual void Free(void* pMemory);
};

struct sub_00000001411C9410_Node
{
    sub_00000001411C9410_Allocator* pAllocator;      // +0x00
};

void sub_00000001411C8210(sub_00000001411C9410_Node* pNode, int nFlags);   // 0x00000001411C8210

// 0x00000001411C9410
void sub_00000001411C9410(sub_00000001411C9410_Node* pNode)
{
    if (pNode)
    {
        sub_00000001411C9410_Allocator* pAllocator = pNode->pAllocator;
        sub_00000001411C8210(pNode, 0);
        pAllocator->Free(pNode);
    }
}
