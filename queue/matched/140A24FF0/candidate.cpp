#include <intrin.h>
#include <new>

struct Allocator_140A24FF0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ErrorInfo_0000000140A31210
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_0000000140A31210() {}
    ErrorInfo_0000000140A31210(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

inline int NextId_140A24FF0()
{
    long nOld = _InterlockedExchangeAdd(&g_0000000141D0B0CC, 1);
    return nOld + 1;
}
struct QueryHeapDesc_140A24FF0
{
    int nType;                                  // 0x00
    unsigned int nCount;                        // 0x04
    unsigned int nNodeMask;                     // 0x08
};
struct QueryPoolDesc_140A24FF0
{
    unsigned char nType;                        // 0x00
    unsigned int nCount;                        // 0x04
};
struct QueryPool_140A24FF0
{
    int nId = NextId_140A24FF0();                // 0x00
    unsigned char nType = 4;                    // 0x04
    int nQueryType = 0;                         // 0x08
    void* pHeap = nullptr;                      // 0x10

    QueryPool_140A24FF0() = default;
};
extern const char g_0000000141767EB0[];   // 0x0000000141767EB0

struct ID3D12Device_140A24FF0;
struct ID3D12DeviceVtbl_140A24FF0
{
    void* aSlots[39];
    int (*CreateQueryHeap)(ID3D12Device_140A24FF0* pThis, const QueryHeapDesc_140A24FF0* pDesc, const void* pId, void** ppHeap);   // 0x138
};
struct ID3D12Device_140A24FF0
{
    const ID3D12DeviceVtbl_140A24FF0* pVtbl;
};

struct Device_0000000140A31210
{
    char pad00[0x10];
    Allocator_140A24FF0* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_140A24FF0* pDevice;            // 0x68

    ErrorInfo_0000000140A31210 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    ErrorInfo_0000000140A31210 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A31210 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A31210 CreateQueryPool(const QueryPoolDesc_140A24FF0* pDesc, QueryPool_140A24FF0** ppPool);
};

// pm_dx12::Device::CreateQueryPool: a query heap for occlusion, timestamps or pipeline statistics.
// 0x0000000140A24FF0
ErrorInfo_0000000140A31210 Device_0000000140A31210::CreateQueryPool(const QueryPoolDesc_140A24FF0* pDesc, QueryPool_140A24FF0** ppPool)
{
    void* pHeap = nullptr;
    QueryHeapDesc_140A24FF0 tHeap;
    tHeap.nNodeMask = 0;
    int nQueryType;
    if (pDesc->nType == 0)
    {
        nQueryType = 0;
        tHeap.nType = 0;
        tHeap.nCount = pDesc->nCount;
    }
    else if (pDesc->nType == 1)
    {
        nQueryType = 2;
        tHeap.nType = 1;
        tHeap.nCount = pDesc->nCount * 2;
    }
    else if (pDesc->nType == 2)
    {
        nQueryType = 3;
        tHeap.nType = 2;
        tHeap.nCount = pDesc->nCount * 2;
    }
    else
        return ErrorInfo_0000000140A31210(1, 0, 0);
    int hResult = pDevice->pVtbl->CreateQueryHeap(pDevice, &tHeap, g_0000000141767EB0, &pHeap);
    if (hResult < 0)
        return sub_0000000140A15620(2, "pm_dx12::Device::CreateQueryPool", sub_0000000140A222E0(hResult), "CreateQueryHeap Failed");
    QueryPool_140A24FF0* pNew = new (pAllocator->Allocate(sizeof(QueryPool_140A24FF0), 8)) QueryPool_140A24FF0();
    pNew->nType = pDesc->nType;
    pNew->nQueryType = nQueryType;
    pNew->pHeap = pHeap;
    *ppPool = pNew;
    return ErrorInfo_0000000140A31210(0, 0, 0);
}
