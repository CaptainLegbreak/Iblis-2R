struct sub_00000001400E8170_Allocator
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Free(void* pBlock) = 0;    // 0x20
};

struct sub_00000001400E8170_Buffer
{
    void* pBlock;                           // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
};

sub_00000001400E8170_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is used through the slot layout 1400E8170 verified with (Free at 0x20)
void sub_00000001400E8170(sub_00000001400E8170_Buffer* pBuffer);   // 0x00000001400E8170

// The buffer destructor (1400E8170), inlined for the last member.
inline void DestroyBuffer_1409CFCF0(sub_00000001400E8170_Buffer* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pBlock = pBuffer->pBlock;
        sub_0000000140B3AC60()->Free(pBlock);
        pBuffer->pBlock = nullptr;
    }
}

struct Releasable_1409CFCF0
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Release() = 0;             // 0x10
};

struct Node_1409CFCF0
{
    void* pUnknown00;                       // 0x00
    sub_00000001400E8170_Buffer aLists[2];  // 0x08 (each a buffer of Releasable_1409CFCF0 pointers)
    sub_00000001400E8170_Buffer tExtra;     // 0x38
};

struct Pool_1409CFCF0
{
    void* pUnknown00;                       // 0x00
    void* pUnknown08;                       // 0x08
    sub_00000001400E8170_Allocator* pAllocator;   // 0x10
};

inline void Delete_1409CFCF0(Pool_1409CFCF0* pPool, Node_1409CFCF0* pNode)
{
    sub_00000001400E8170_Allocator* pAllocator = pPool->pAllocator;
    DestroyBuffer_1409CFCF0(&pNode->tExtra);
    sub_00000001400E8170_Buffer* pBuffer = &pNode->tExtra;
    long long n = 2;
    do
    {
        --pBuffer;
        sub_00000001400E8170(pBuffer);
    } while (--n);
    pAllocator->Free(pNode);
}

// Frees a node: releases every object its two lists hold, destroys its buffers and returns it to the pool's
// allocator.
// 0x00000001409CFCF0
void sub_00000001409CFCF0(Pool_1409CFCF0* pPool, Node_1409CFCF0* pNode)
{
    if (!pNode)
        return;
    for (sub_00000001400E8170_Buffer& tList : pNode->aLists)
    {
        Releasable_1409CFCF0** pItem = (Releasable_1409CFCF0**)tList.pBlock;
        Releasable_1409CFCF0** pEnd = pItem + tList.nSize;
        for (; pItem != pEnd; ++pItem)
        {
            if (*pItem)
                (*pItem)->Release();
        }
    }
    Delete_1409CFCF0(pPool, pNode);
}
