// Allocates a 32-byte node from the owner's allocator, gives it the next id from the global counter and the key and
// value from the source, hands it back through ppNode and reports success.
#include <cstring>
#include <intrin.h>

extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

struct IAllocator_1409CB040
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

struct Value_1409CB040 { int nFirst; int nSecond; };

struct Source_1409CB040
{
    void* pKey;                 // 0x00
    Value_1409CB040 tValue;     // 0x08
};

struct Node_1409CB040
{
    int nId;                    // 0x00
    void* pKey;                 // 0x08
    void* pValue;               // 0x10
    void* unk0x18;
};

struct Result_1409CB040
{
    short nCode;
    int nDetail;
};

struct Factory_1409CB040
{
    void* unk0x00;
    void* unk0x08;
    IAllocator_1409CB040* pAllocator;   // 0x10

    Result_1409CB040 Create(const Source_1409CB040& rSource, Node_1409CB040** ppNode);
};

// 0x00000001409CB040
Result_1409CB040 Factory_1409CB040::Create(const Source_1409CB040& rSource, Node_1409CB040** ppNode)
{
    void* pKey = rSource.pKey;
    Node_1409CB040* pNode = (Node_1409CB040*)pAllocator->Allocate(0x20, 8);
    memset(pNode, 0, sizeof(*pNode));
    int nId = _InterlockedExchangeAdd((long volatile*)&g_0000000141C1DD88, 1) + 1;
    pNode->pKey = pKey;
    pNode->nId = nId;
    pNode->pValue = 0;
    ((Value_1409CB040*)&pNode->pValue)->nFirst = rSource.tValue.nFirst;
    ((Value_1409CB040*)&pNode->pValue)->nSecond = rSource.tValue.nSecond;
    *ppNode = pNode;
    Result_1409CB040 tResult;
    tResult.nCode = 0;
    tResult.nDetail = 0;
    return tResult;
}
