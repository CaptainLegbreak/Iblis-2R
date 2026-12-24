#include <intrin.h>
#include <new>

struct Allocator_1409B23E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ErrorInfo_00000001409BE600
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_00000001409BE600() {}
    ErrorInfo_00000001409BE600(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

inline int NextId_1409B23E0()
{
    long nOld = _InterlockedExchangeAdd(&g_0000000141C1DD88, 1);
    return nOld + 1;
}
struct QueryHeapDesc_1409B23E0
{
    int nType;                                  // 0x00
    unsigned int nCount;                        // 0x04
    unsigned int nNodeMask;                     // 0x08
};
struct QueryPoolDesc_1409B23E0
{
    unsigned char nType;                        // 0x00
    unsigned int nCount;                        // 0x04
};
struct QueryPool_1409B23E0
{
    int nId = NextId_1409B23E0();                // 0x00
    unsigned char nType = 4;                    // 0x04
    int nQueryType = 0;                         // 0x08
    void* pHeap = nullptr;                      // 0x10

    QueryPool_1409B23E0() = default;
};
extern const char g_000000014167AC80[];   // 0x000000014167AC80

struct ID3D12Device_1409B23E0;
struct ID3D12DeviceVtbl_1409B23E0
{
    void* aSlots[39];
    int (*CreateQueryHeap)(ID3D12Device_1409B23E0* pThis, const QueryHeapDesc_1409B23E0* pDesc, const void* pId, void** ppHeap);   // 0x138
};
struct ID3D12Device_1409B23E0
{
    const ID3D12DeviceVtbl_1409B23E0* pVtbl;
};

struct Device_00000001409BE600
{
    char pad00[0x10];
    Allocator_1409B23E0* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_1409B23E0* pDevice;            // 0x68

    ErrorInfo_00000001409BE600 sub_00000001409AF6D0(int hResult);   // 0x00000001409AF6D0
    ErrorInfo_00000001409BE600 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BE600 tInfo, const char* szWhat);   // 0x00000001409A2A10
    ErrorInfo_00000001409BE600 CreateQueryPool(const QueryPoolDesc_1409B23E0* pDesc, QueryPool_1409B23E0** ppPool);
};

// pm_dx12::Device::CreateQueryPool: a query heap for occlusion, timestamps or pipeline statistics.
// 0x00000001409B23E0
ErrorInfo_00000001409BE600 Device_00000001409BE600::CreateQueryPool(const QueryPoolDesc_1409B23E0* pDesc, QueryPool_1409B23E0** ppPool)
{
    void* pHeap = nullptr;
    QueryHeapDesc_1409B23E0 tHeap;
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
        return ErrorInfo_00000001409BE600(1, 0, 0);
    int hResult = pDevice->pVtbl->CreateQueryHeap(pDevice, &tHeap, g_000000014167AC80, &pHeap);
    if (hResult < 0)
        return sub_00000001409A2A10(2, "pm_dx12::Device::CreateQueryPool", sub_00000001409AF6D0(hResult), "CreateQueryHeap Failed");
    QueryPool_1409B23E0* pNew = new (pAllocator->Allocate(sizeof(QueryPool_1409B23E0), 8)) QueryPool_1409B23E0();
    pNew->nType = pDesc->nType;
    pNew->nQueryType = nQueryType;
    pNew->pHeap = pHeap;
    *ppPool = pNew;
    return ErrorInfo_00000001409BE600(0, 0, 0);
}
