struct sub_0000000140BC7BB0_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140BC7BB0_Object
{
    sub_0000000140BC7BB0_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_0000000140297050
{
    void* pPrev;                            // 0x00
    void* pNext;                            // 0x08
    void* pUnk10;                           // 0x10
    void* pUnk18;                           // 0x18
    int nUnk20;                             // 0x20
    int aValues[11];                        // 0x24
};

void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
extern sub_0000000140BC7BB0_Object g_0000000141E152C0;   // 0x0000000141E152C0
extern _RTL_SRWLOCK g_0000000141E15358;   // 0x0000000141E15358

// Takes a node from the shared pool under its lock and clears it.
// 0x0000000140297050
Node_0000000140297050* sub_0000000140297050()
{
    AcquireSRWLockExclusive(&g_0000000141E15358);
    Node_0000000140297050* pNode = (Node_0000000140297050*)sub_0000000140BC8000(&g_0000000141E152C0);
    ReleaseSRWLockExclusive(&g_0000000141E15358);
    pNode->pUnk10 = nullptr;
    pNode->pUnk18 = nullptr;
    for (int i = 0; i < 11; ++i)
        pNode->aValues[i] = 0;
    pNode->pPrev = nullptr;
    pNode->pNext = nullptr;
    pNode->nUnk20 = 0;
    return pNode;
}
