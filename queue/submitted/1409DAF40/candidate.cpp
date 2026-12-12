struct Memory_1409DAF40;
typedef void* (*AllocFn_1409DAF40)(Memory_1409DAF40* pMemory, long nSize);

struct Memory_1409DAF40
{
    void* pUser;
    AllocFn_1409DAF40 pfnAlloc;   // 0x08
};

struct Node_1409DAF40
{
    Memory_1409DAF40* pMemory;
};

// 0x00000001409DAF40
int sub_00000001409DAF40(Memory_1409DAF40* pMemory, Node_1409DAF40** ppNode)
{
    *ppNode = nullptr;
    Node_1409DAF40* pNode = (Node_1409DAF40*)pMemory->pfnAlloc(pMemory, 8);
    if (!pNode)
        return 0x40;
    pNode->pMemory = pMemory;
    *ppNode = pNode;
    return 0;
}
