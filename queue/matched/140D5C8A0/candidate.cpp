struct Target_140D5C8A0
{
    void* pInner;                   // 0x00
};

struct Counter_140D5C8A0
{
    char pad_0000[0x8];             // 0x00
    volatile int nCount;            // 0x08
};

struct Block_140D5C8A0
{
    char pad_0000[0x8];             // 0x00
    Counter_140D5C8A0* pCounter;         // 0x08
    Target_140D5C8A0* pTarget;              // 0x10
};

struct Handle_140D5C8A0
{
    Block_140D5C8A0* pBlock;             // 0x00
};

inline bool IsExpired_140D5C8A0(Block_140D5C8A0* pBlock)
{
    return pBlock->pCounter ? pBlock->pCounter->nCount == 0 : true;
}

int sub_0000000140D7F6D0(unsigned long long nHandle, bool* pPlaying);   // 0x0000000140D7F6D0

// 0x0000000140D5C8A0
bool sub_0000000140D5C8A0(void* pContext, Handle_140D5C8A0* pHandle, void* pArg)
{
    if (!pHandle->pBlock || IsExpired_140D5C8A0(pHandle->pBlock))
    {
        return false;
    }
    Target_140D5C8A0* pTarget = pHandle->pBlock->pTarget;
    if (!pTarget || !pTarget->pInner)
    {
        return false;
    }
    return sub_0000000140D7F6D0((unsigned long long)pTarget->pInner, (bool*)pArg) == 0;
}
