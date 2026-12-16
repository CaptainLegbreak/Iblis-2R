// Returns every node of two used lists to their pools' free lists, then resets to the base vtable.
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct PoolNode_140A566E0
{
    PoolNode_140A566E0* pNext;              // 0x00
};

struct Pool_140A566E0
{
    void* pReserved;                        // 0x00
    PoolNode_140A566E0* pFree;              // 0x08

    void Release(PoolNode_140A566E0* pNode)
    {
        pNode->pNext = pFree;
        pFree = pNode;
    }
};

struct Owner_140A566E0
{
    const void* pVtbl;                      // 0x00
    unsigned char pad08[0x40 - 0x08];
    Pool_140A566E0* pSecondPool;            // 0x40
    PoolNode_140A566E0* pSecondUsed;        // 0x48
    unsigned char pad50[0x68 - 0x50];
    Pool_140A566E0* pFirstPool;             // 0x68
    PoolNode_140A566E0* pFirstUsed;         // 0x70
};

// 0x0000000140A566E0
void sub_0000000140A566E0(Owner_140A566E0* pThis)
{
    for (PoolNode_140A566E0* pNode = pThis->pFirstUsed; pNode; )
    {
        PoolNode_140A566E0* pNext = pNode->pNext;
        pThis->pFirstPool->Release(pNode);
        pNode = pNext;
    }
    for (PoolNode_140A566E0* pNode = pThis->pSecondUsed; pNode; )
    {
        PoolNode_140A566E0* pNext = pNode->pNext;
        pThis->pSecondPool->Release(pNode);
        pNode = pNext;
    }
    pThis->pVtbl = g_00000001417320E0;
}
