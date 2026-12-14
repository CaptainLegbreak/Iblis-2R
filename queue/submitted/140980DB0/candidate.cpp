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

struct SmallVector_140980DB0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned char aInline[0x80];            // 0x18

    SmallVector_140980DB0()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x8000000000000010ULL;
    }
};

struct Node_140980DB0
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
    void* pUnk10;                           // 0x10
    int nUnk18;                             // 0x18
    void* pUnk20;                           // 0x20
    int nUnk28;                             // 0x28
    SmallVector_140980DB0 tFirst;           // 0x30
    SmallVector_140980DB0 tSecond;          // 0xC8
    int nUnk160;                            // 0x160
};

inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
extern sub_0000000140BC7BB0_Object g_0000000141E4F810;   // 0x0000000141E4F810
extern _RTL_SRWLOCK g_0000000141E4F8A8;   // 0x0000000141E4F8A8

// Takes a node from the shared pool under its lock and sets it up empty (two empty inline vectors).
// 0x0000000140980DB0
Node_140980DB0* sub_0000000140980DB0()
{
    AcquireSRWLockExclusive(&g_0000000141E4F8A8);
    Node_140980DB0* pNode = (Node_140980DB0*)sub_0000000140BC8000(&g_0000000141E4F810);
    ReleaseSRWLockExclusive(&g_0000000141E4F8A8);
    pNode->pUnk08 = nullptr;
    pNode->nUnk18 = 0;
    pNode->pUnk20 = nullptr;
    pNode->nUnk28 = 0;
    new (&pNode->tFirst) SmallVector_140980DB0();
    new (&pNode->tSecond) SmallVector_140980DB0();
    pNode->nUnk160 = 0;
    return pNode;
}
