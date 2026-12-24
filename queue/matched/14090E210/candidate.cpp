#include <new>

struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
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

struct SmallVector_14090E210
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned char aInline[0x80];            // 0x18

    SmallVector_14090E210()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x8000000000000010ULL;
    }
};

struct Node_14090E210
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
    void* pUnk10;                           // 0x10
    int nUnk18;                             // 0x18
    void* pUnk20;                           // 0x20
    int nUnk28;                             // 0x28
    SmallVector_14090E210 tFirst;           // 0x30
    SmallVector_14090E210 tSecond;          // 0xC8
    int nUnk160;                            // 0x160
};


void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
extern sub_0000000140B4D810_Object g_0000000141D60560;   // 0x0000000141D60560
extern _RTL_SRWLOCK g_0000000141D605F8;   // 0x0000000141D605F8

// Takes a node from the shared pool under its lock and sets it up empty (two empty inline vectors).
// 0x000000014090E210
Node_14090E210* sub_000000014090E210()
{
    AcquireSRWLockExclusive(&g_0000000141D605F8);
    Node_14090E210* pNode = (Node_14090E210*)sub_0000000140B4DC60(&g_0000000141D60560);
    ReleaseSRWLockExclusive(&g_0000000141D605F8);
    pNode->pUnk08 = nullptr;
    pNode->nUnk18 = 0;
    pNode->pUnk20 = nullptr;
    pNode->nUnk28 = 0;
    new (&pNode->tFirst) SmallVector_14090E210();
    new (&pNode->tSecond) SmallVector_14090E210();
    pNode->nUnk160 = 0;
    return pNode;
}
