// Returns every node of two used lists to their pools' free lists, then resets to the base vtable.
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct PoolNode_1409E39F0
{
    PoolNode_1409E39F0* pNext;              // 0x00
};

struct Pool_1409E39F0
{
    void* pReserved;                        // 0x00
    PoolNode_1409E39F0* pFree;              // 0x08

    void Release(PoolNode_1409E39F0* pNode)
    {
        pNode->pNext = pFree;
        pFree = pNode;
    }
};

struct Owner_1409E39F0
{
    const void* pVtbl;                      // 0x00
    unsigned char pad08[0x40 - 0x08];
    Pool_1409E39F0* pSecondPool;            // 0x40
    PoolNode_1409E39F0* pSecondUsed;        // 0x48
    unsigned char pad50[0x68 - 0x50];
    Pool_1409E39F0* pFirstPool;             // 0x68
    PoolNode_1409E39F0* pFirstUsed;         // 0x70
};

// 0x00000001409E39F0
void sub_00000001409E39F0(Owner_1409E39F0* pThis)
{
    for (PoolNode_1409E39F0* pNode = pThis->pFirstUsed; pNode; )
    {
        PoolNode_1409E39F0* pNext = pNode->pNext;
        pThis->pFirstPool->Release(pNode);
        pNode = pNext;
    }
    for (PoolNode_1409E39F0* pNode = pThis->pSecondUsed; pNode; )
    {
        PoolNode_1409E39F0* pNext = pNode->pNext;
        pThis->pSecondPool->Release(pNode);
        pNode = pNext;
    }
    pThis->pVtbl = g_0000000141645A60;
}
