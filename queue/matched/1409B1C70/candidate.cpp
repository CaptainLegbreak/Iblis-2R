#include <intrin.h>
#include <new>

struct Allocator_1409B0ED0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
template <class T> inline T* NewArray_1409B1C70(Allocator_1409B0ED0* pAllocator, unsigned long long nCount)
{
    return (T*)pAllocator->Allocate(nCount * sizeof(T), alignof(T));
}
struct ErrorInfo_00000001409BE600
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_00000001409BE600() {}
    ErrorInfo_00000001409BE600(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

void sub_00000001409A4740(char* pIndex, void* pKey);   // 0x00000001409A4740

struct Slice
{
    unsigned long long nHandle;                 // 0x00
    void* pBlock;                               // 0x08, or the heap on the shader's side
};
struct Arena
{
    char pad00[0xF8];
    unsigned int nIncrement;                    // 0xF8
    char padFC[0x100 - 0xFC];

    void Free(Slice& t) { sub_00000001409A4740((char*)this, t.pBlock); }
};
bool sub_00000001409ADF90(Arena* self, unsigned int nCount, Slice* pCpu, Slice* pGpu, void* pName);   // 0x00000001409ADF90

inline int NextId_1409B1C70()
{
    long nOld = _InterlockedExchangeAdd(&g_0000000141C1DD88, 1);
    return nOld + 1;
}

struct DescriptorRange_1409B1C70
{
    unsigned char nKind;                        // 0x00
    unsigned int nRegister;                     // 0x04
    unsigned int nSpace;                        // 0x08
    unsigned int nCount;                        // 0x0C
};
struct DescriptorTableDesc_1409B1C70
{
    unsigned int nRanges;                       // 0x00
    const DescriptorRange_1409B1C70* pRanges;         // 0x08
};
struct DescriptorTable_1409B1C70
{
    int nId = NextId_1409B1C70();                     // 0x00
    Arena* pHeap = nullptr;  // 0x08
    Slice tCpu = {};             // 0x10
    Slice tGpu = {};                // 0x20
    unsigned int nDescriptors = 0;              // 0x30
    unsigned int* pOffsets = nullptr;           // 0x38
    unsigned int nRanges = 0;                   // 0x40
    void** ppObjects;                           // 0x48
};

struct ID3D12Device_1409B1C70;
struct ID3D12DeviceVtbl_1409B1C70
{
    void* aSlots[24];
    void (*CopyDescriptorsSimple)(ID3D12Device_1409B1C70* pThis, unsigned int nCount, unsigned long long nTo, unsigned long long nFrom, int nHeapType);   // 0xC0
};
struct ID3D12Device_1409B1C70
{
    const ID3D12DeviceVtbl_1409B1C70* pVtbl;
};

struct Device_00000001409BE600
{
    char pad00[0x10];
    Allocator_1409B0ED0* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_1409B1C70* pDevice;                  // 0x68
    char pad70[0x7D8 - 0x70];
    Arena tSamplers;         // 0x7D8
    char pad8D8[0x100];
    Arena tDescriptors;      // 0x9D8
    char padAD8[0xAF8 - 0xAD8];
    Slice tNullConstants;        // 0xAF8
    Slice tNullResource;         // 0xB08
    Slice tNullAccess;           // 0xB18
    char padB28[0xB48 - 0xB28];
    Slice tNullSampler;          // 0xB48

    ErrorInfo_00000001409BE600 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BE600 tInfo, const char* szWhat);   // 0x00000001409A2A10
    ErrorInfo_00000001409BE600 CreateDescriptorTable(const DescriptorTableDesc_1409B1C70* pDesc, DescriptorTable_1409B1C70** ppTable);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B1C70
{
    F tFunc;
    bool bActive;

    Guard_1409B1C70(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B1C70()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateDescriptorTable: a run of descriptors in the sampler heap or in the heap of everything else,
// filled with empty descriptors of each range's kind.
// 0x00000001409B1C70
ErrorInfo_00000001409BE600 Device_00000001409BE600::CreateDescriptorTable(const DescriptorTableDesc_1409B1C70* pDesc, DescriptorTable_1409B1C70** ppTable)
{
    DescriptorTable_1409B1C70* pTable = new (pAllocator->Allocate(sizeof(DescriptorTable_1409B1C70), 8)) DescriptorTable_1409B1C70();
    auto tClean = [&]
    {
        if (pTable)
        {
            pAllocator->Free(pTable->ppObjects);
            pAllocator->Free(pTable->pOffsets);
            pTable->pHeap->Free(pTable->tCpu);
            pAllocator->Free(pTable);
        }
    };
    Guard_1409B1C70<decltype(tClean)> tGuard(tClean);

    pTable->nRanges = pDesc->nRanges;
    pTable->pOffsets = NewArray_1409B1C70<unsigned int>(pAllocator, pTable->nRanges);
    unsigned int nOthers = 0;
    unsigned int nSamplers = 0;
    unsigned int nOffset = 0;
    for (unsigned int i = 0; i < pDesc->nRanges; ++i)
    {
        const DescriptorRange_1409B1C70& tRange = pDesc->pRanges[i];
        pTable->nDescriptors += tRange.nCount;
        pTable->pOffsets[i] = nOffset;
        nOffset += tRange.nCount;
        if (tRange.nKind == 7)
        {
            pTable->pHeap = &tSamplers;
            ++nSamplers;
        }
        else
        {
            pTable->pHeap = &tDescriptors;
            ++nOthers;
        }
    }
    if (nSamplers && nOthers)
        return sub_00000001409A2A10(2, "pm_dx12::Device::CreateDescriptorTable", ErrorInfo_00000001409BE600(1, 0, 0), "Samplers must be in separate heaps");
    if (pTable->pHeap)
    {
        if (!sub_00000001409ADF90(pTable->pHeap, pTable->nDescriptors, &pTable->tCpu, &pTable->tGpu, (void*)"pmDescriptorTable"))
            return sub_00000001409A2A10(2, "pm_dx12::Device::CreateDescriptorTable", ErrorInfo_00000001409BE600(2, 0, 0), "AllocDescriptors Failed");
        for (unsigned int i = 0; i < pDesc->nRanges; ++i)
        {
            const DescriptorRange_1409B1C70& tRange = pDesc->pRanges[i];
            const unsigned int nIncrement = pTable->pHeap->nIncrement;
            unsigned long long nHandle = pTable->tCpu.nHandle + pTable->pOffsets[i] * nIncrement;
            switch (tRange.nKind)
            {
            case 2:
                for (unsigned int j = 0; j < tRange.nCount; ++j)
                {
                    pDevice->pVtbl->CopyDescriptorsSimple(pDevice, 1, nHandle, tNullConstants.nHandle, 0);
                    nHandle += nIncrement;
                }
                break;
            case 0:
            case 1:
            case 3:
                for (unsigned int j = 0; j < tRange.nCount; ++j)
                {
                    pDevice->pVtbl->CopyDescriptorsSimple(pDevice, 1, nHandle, tNullResource.nHandle, 0);
                    nHandle += nIncrement;
                }
                break;
            case 4:
            case 5:
            case 6:
                for (unsigned int j = 0; j < tRange.nCount; ++j)
                {
                    pDevice->pVtbl->CopyDescriptorsSimple(pDevice, 1, nHandle, tNullAccess.nHandle, 0);
                    nHandle += nIncrement;
                }
                break;
            case 7:
                for (unsigned int j = 0; j < tRange.nCount; ++j)
                {
                    pDevice->pVtbl->CopyDescriptorsSimple(pDevice, 1, nHandle, tNullSampler.nHandle, 1);
                    nHandle += nIncrement;
                }
                break;
            }
        }
    }
    pTable->ppObjects = NewArray_1409B1C70<void*>(pAllocator, pTable->nDescriptors);
    for (unsigned int i = 0; i < pTable->nDescriptors; ++i)
        pTable->ppObjects[i] = nullptr;
    *ppTable = pTable;
    tGuard.Dismiss();
    return ErrorInfo_00000001409BE600(0, 0, 0);
}
