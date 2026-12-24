// Allocates a 48-byte node from the owner's allocator, gives it the next id from the shared counter, takes a
// reference on the source's shared object and copies its two fields swapped, hands the node back and reports success.
#include <cstring>
#include <intrin.h>

extern long volatile g_0000000141C1DD88;   // 0x0000000141C1DD88

struct IAllocator_1409CB450
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

struct IShared_1409CB450
{
    virtual void Slot0();
    virtual void AddRef();
};

struct Inner_1409CB450
{
    void* unk0x00;
    IShared_1409CB450* pShared;  // 0x08
    void* pFirst;                // 0x10
    void* pSecond;               // 0x18
};

struct Source_1409CB450
{
    void* unk0x00;
    Inner_1409CB450* pInner;     // 0x08
};

struct Pair_1409CB450
{
    void* pSecond;               // 0x00
    void* pFirst;                // 0x08
    void* unk0x10;

    Pair_1409CB450() : pSecond(0), pFirst(0), unk0x10(0) {}
};

struct Node_1409CB450
{
    int nId;                     // 0x00
    IShared_1409CB450* pShared;  // 0x08
    Pair_1409CB450 tPair;        // 0x10
    void* unk0x28;
};

struct Result_1409CB040
{
    short nCode;
    int nDetail;
};

struct Factory_1409CB450
{
    void* unk0x00;
    void* unk0x08;
    IAllocator_1409CB450* pAllocator;   // 0x10

    Result_1409CB040 Create(const Source_1409CB450& rSource, Node_1409CB450** ppNode);
};

// 0x00000001409CB450
Result_1409CB040 Factory_1409CB450::Create(const Source_1409CB450& rSource, Node_1409CB450** ppNode)
{
    Node_1409CB450* pNode = (Node_1409CB450*)pAllocator->Allocate(0x30, 8);
    memset(pNode, 0, sizeof(*pNode));
    int nId = _InterlockedExchangeAdd(&g_0000000141C1DD88, 1) + 1;
    pNode->pShared = 0;
    pNode->nId = nId;
    pNode->tPair = Pair_1409CB450();
    IShared_1409CB450* pShared = (IShared_1409CB450*)rSource.pInner;
    if (pShared)
    {
        pShared = ((Inner_1409CB450*)pShared)->pShared;
        if (pShared)
            pShared->AddRef();
    }
    pNode->pShared = pShared;
    if (Inner_1409CB450* pInner = rSource.pInner)
    {
        pNode->tPair.pFirst = pInner->pFirst;
        pNode->tPair.pSecond = pInner->pSecond;
    }
    *ppNode = pNode;
    Result_1409CB040 tResult;
    tResult.nCode = 0;
    tResult.nDetail = 0;
    return tResult;
}
