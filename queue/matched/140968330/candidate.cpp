struct Memory_140968330;
typedef void* (*AllocFn_140968330)(Memory_140968330* pMemory, long nSize);

struct Memory_140968330
{
    void* pUser;
    AllocFn_140968330 pfnAlloc;   // 0x08
};

struct Node_140968330
{
    Memory_140968330* pMemory;
};

// 0x0000000140968330
int sub_0000000140968330(Memory_140968330* pMemory, Node_140968330** ppNode)
{
    *ppNode = nullptr;
    Node_140968330* pNode = (Node_140968330*)pMemory->pfnAlloc(pMemory, 8);
    if (!pNode)
        return 0x40;
    pNode->pMemory = pMemory;
    *ppNode = pNode;
    return 0;
}
