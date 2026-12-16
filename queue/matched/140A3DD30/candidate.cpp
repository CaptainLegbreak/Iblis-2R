// Allocates a 32-byte node from the owner's allocator, gives it the next id from the global counter and the key and
// value from the source, hands it back through ppNode and reports success.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern long volatile g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct IAllocator_140A3DD30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

struct Value_140A3DD30 { int nFirst; int nSecond; };

struct Source_140A3DD30
{
    void* pKey;                 // 0x00
    Value_140A3DD30 tValue;     // 0x08
};

struct Node_140A3DD30
{
    int nId;                    // 0x00
    void* pKey;                 // 0x08
    void* pValue;               // 0x10
    void* unk0x18;
};

struct Result_140A3DD30
{
    short nCode;
    int nDetail;
};

struct Factory_140A3DD30
{
    void* unk0x00;
    void* unk0x08;
    IAllocator_140A3DD30* pAllocator;   // 0x10

    Result_140A3DD30 Create(const Source_140A3DD30& rSource, Node_140A3DD30** ppNode);
};

// 0x0000000140A3DD30
Result_140A3DD30 Factory_140A3DD30::Create(const Source_140A3DD30& rSource, Node_140A3DD30** ppNode)
{
    void* pKey = rSource.pKey;
    Node_140A3DD30* pNode = (Node_140A3DD30*)pAllocator->Allocate(0x20, 8);
    memset(pNode, 0, sizeof(*pNode));
    int nId = _InterlockedExchangeAdd(&g_0000000141D0B0CC, 1) + 1;
    pNode->pKey = pKey;
    pNode->nId = nId;
    pNode->pValue = 0;
    ((Value_140A3DD30*)&pNode->pValue)->nFirst = rSource.tValue.nFirst;
    ((Value_140A3DD30*)&pNode->pValue)->nSecond = rSource.tValue.nSecond;
    *ppNode = pNode;
    Result_140A3DD30 tResult;
    tResult.nCode = 0;
    tResult.nDetail = 0;
    return tResult;
}
