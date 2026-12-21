// Allocates a 48-byte node from the owner's allocator, gives it the next id from the shared counter, takes a
// reference on the source's shared object and copies its two fields swapped, hands the node back and reports success.
#include <cstring>
#include <intrin.h>

extern long volatile g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct IAllocator_140A3E140
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

struct IShared_140A3E140
{
    virtual void Slot0();
    virtual void AddRef();
};

struct Inner_140A3E140
{
    void* unk0x00;
    IShared_140A3E140* pShared;  // 0x08
    void* pFirst;                // 0x10
    void* pSecond;               // 0x18
};

struct Source_140A3E140
{
    void* unk0x00;
    Inner_140A3E140* pInner;     // 0x08
};

struct Pair_140A3E140
{
    void* pSecond;               // 0x00
    void* pFirst;                // 0x08
    void* unk0x10;

    Pair_140A3E140() : pSecond(0), pFirst(0), unk0x10(0) {}
};

struct Node_140A3E140
{
    int nId;                     // 0x00
    IShared_140A3E140* pShared;  // 0x08
    Pair_140A3E140 tPair;        // 0x10
    void* unk0x28;
};

struct Result_140A3DD30
{
    short nCode;
    int nDetail;
};

struct Factory_140A3E140
{
    void* unk0x00;
    void* unk0x08;
    IAllocator_140A3E140* pAllocator;   // 0x10

    Result_140A3DD30 Create(const Source_140A3E140& rSource, Node_140A3E140** ppNode);
};

// 0x0000000140A3E140
Result_140A3DD30 Factory_140A3E140::Create(const Source_140A3E140& rSource, Node_140A3E140** ppNode)
{
    Node_140A3E140* pNode = (Node_140A3E140*)pAllocator->Allocate(0x30, 8);
    memset(pNode, 0, sizeof(*pNode));
    int nId = _InterlockedExchangeAdd(&g_0000000141D0B0CC, 1) + 1;
    pNode->pShared = 0;
    pNode->nId = nId;
    pNode->tPair = Pair_140A3E140();
    IShared_140A3E140* pShared = (IShared_140A3E140*)rSource.pInner;
    if (pShared)
    {
        pShared = ((Inner_140A3E140*)pShared)->pShared;
        if (pShared)
            pShared->AddRef();
    }
    pNode->pShared = pShared;
    if (Inner_140A3E140* pInner = rSource.pInner)
    {
        pNode->tPair.pFirst = pInner->pFirst;
        pNode->tPair.pSecond = pInner->pSecond;
    }
    *ppNode = pNode;
    Result_140A3DD30 tResult;
    tResult.nCode = 0;
    tResult.nDetail = 0;
    return tResult;
}
