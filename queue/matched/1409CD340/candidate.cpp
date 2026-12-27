#include <intrin.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

inline long NextId_1409CD340()
{
    const long nOld = _InterlockedExchangeAdd(&g_0000000141C1DD88, 1);
    return nOld + 1;
}

struct IUnknown_1409CB600
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct ID3D11SamplerState_1409D5910 : IUnknown_1409CB600
{
};
struct SamplerDesc_1409D5910;

struct Error_1409D5910
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_1409D5910() {}
    explicit Error_1409D5910(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

inline void SetError_1409D5910(Error_1409D5910* pError, long hResult)
{
    switch (hResult)
    {
    case 0:
        pError->nCode = 0;
        pError->nCategory = 4;
        pError->hResult = 0;
        break;
    case (long)0x8007000E:
        pError->nCode = 2;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    case (long)0x887A0001:
    case (long)0x887A0005:
    case (long)0x887A0006:
    case (long)0x887A0007:
    case (long)0x887A0020:
        pError->nCode = 3;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    default:
        pError->nCode = 1;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    }
}
inline Error_1409D5910 MakeError_1409D5910(long hResult)
{
    Error_1409D5910 tError;
    SetError_1409D5910(&tError, hResult);
    return tError;
}

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B17F0
{
    F tFunc;
    bool bActive;

    Guard_1409B17F0(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B17F0()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// Who sees a range of descriptors: the index of every table below
enum { VISIBLE_VERTEX = 0, VISIBLE_HULL = 1, VISIBLE_DOMAIN = 2, VISIBLE_GEOMETRY = 3, VISIBLE_PIXEL = 6, VISIBLE_COMPUTE = 7 };

struct DescriptorRange_1409CD340
{
    unsigned char nType;                // 0x00
    unsigned char n01;
    unsigned char nVisibility;          // 0x02
    unsigned int nRegister;             // 0x04
    unsigned int n08;
    unsigned int nCount;                // 0x0C
};
struct DescriptorTable_1409CD340
{
    unsigned int nRanges;               // 0x00
    const DescriptorRange_1409CD340* pRanges; // 0x08
};
struct RootConstants_1409CD340
{
    unsigned char nVisibility;          // 0x00
    unsigned int nRegister;             // 0x04
};
struct RootSlot_1409CD340
{
    unsigned char nType;                // 0x00 (0 a table, 1 a single constant buffer)
    union                               // 0x08
    {
        DescriptorTable_1409CD340 tTable;
        RootConstants_1409CD340 tConstants;
    };
    void* p18;
};
struct StaticSampler_1409CD340
{
    unsigned char aDesc[0x24];          // 0x00 (the sampler's description)
    unsigned char nVisibility;          // 0x24
    unsigned int nRegister;             // 0x28
};
struct RootSignatureDesc_1409CD340
{
    unsigned int nSlots;                // 0x00
    const RootSlot_1409CD340* pSlots;         // 0x08
    unsigned int nSamplers;             // 0x10
    const StaticSampler_1409CD340* pSamplers; // 0x18
};

// What a range is in terms of the device: how it is bound, for which stage, and where
struct BindRange_1409CD340
{
    int nBinding;                       // 0x00
    unsigned char nVisibility;          // 0x04
    unsigned int nRegister;             // 0x08
    unsigned int nCount;                // 0x0C
    int nFirst;                         // 0x10
};
struct BindSampler_1409CD340
{
    unsigned char nVisibility;          // 0x00
    unsigned int nRegister;             // 0x04
    ID3D11SamplerState_1409D5910* pState;   // 0x08
    void* p10;
};

// The registers in use, a bit each
struct SlotMasks_1409CD340
{
    unsigned long long nVertexResources;    // 0x00
    unsigned long long nVertexConstants;    // 0x08
    unsigned long long nPixelResources;     // 0x10
    unsigned long long nPixelUnordered;     // 0x18
    unsigned long long nPixelConstants;     // 0x20
    unsigned long long nHullResources;      // 0x28
    unsigned long long nHullConstants;      // 0x30
    unsigned long long nDomainResources;    // 0x38
    unsigned long long nDomainConstants;    // 0x40
    unsigned long long nGeometryResources;  // 0x48
    unsigned long long nGeometryConstants;  // 0x50
    unsigned long long nComputeResources;   // 0x58
    unsigned long long nComputeUnordered;   // 0x60
    unsigned long long nComputeConstants;   // 0x68
};

struct RootSignature_1409CD340
{
    long nId = NextId_1409CD340();            // 0x00
    unsigned int nSlots = 0;            // 0x04
    unsigned int nRanges = 0;           // 0x08
    unsigned int nSamplers = 0;         // 0x0C
    unsigned char* pFirstRanges = nullptr;  // 0x10
    BindRange_1409CD340* pRanges = nullptr;   // 0x18
    BindSampler_1409CD340* pSamplers = nullptr;   // 0x20
    SlotMasks_1409CD340 tMasks = {};          // 0x28

    RootSignature_1409CD340() = default;
};

extern const int g_000000014158F108[8];   // 0x000000014158F108
extern const int g_000000014158F058[8];   // 0x000000014158F058
extern const int g_000000014158F038[8];   // 0x000000014158F038

// Several arrays in one block of memory: first their places are added up, then the block is taken
struct Layout_1409CD340
{
    IAllocator_415AEB00* pAllocator;
    unsigned long long nSize;
    char* pMemory;

    explicit Layout_1409CD340(IAllocator_415AEB00* p) : pAllocator(p), nSize(0), pMemory(nullptr) {}
    template <class T> unsigned long long Add(unsigned long long nCount)
    {
        const unsigned long long nAt = (nSize + alignof(T) - 1) & ~(unsigned long long)(alignof(T) - 1);
        nSize = nAt + nCount * sizeof(T);
        return nAt;
    }
    void Allocate() { pMemory = (char*)pAllocator->Allocate(nSize, 16); }
    // Starts the objects of an array at their place
    template <class T> static T* Get(void* pBase, unsigned long long nAt, unsigned long long nCount)
    {
        T* p = (T*)((char*)pBase + nAt);
        for (unsigned long long i = 0; i < nCount; ++i)
            new (&p[i]) T;
        return p;
    }
};

inline unsigned long long RegisterMask_1409CD340(const DescriptorRange_1409CD340* pRange)
{
    return ((1ULL << pRange->nCount) - 1) << pRange->nRegister;
}

struct Device_1409CD340
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char unk018[0x270 - 0x18];
    unsigned int nCaps : 28;            // 0x270
    unsigned int bConstantOffsets : 1;
    unsigned int nCaps29 : 3;

    void DestroyRootSignature(RootSignature_1409CD340* pSignature)
    {
        if (pSignature)
        {
            for (unsigned int i = 0; i < pSignature->nSamplers; ++i)
            {
                BindSampler_1409CD340* pSampler = &pSignature->pSamplers[i];
                if (pSampler->pState)
                {
                    pSampler->pState->Release();
                    pSampler->pState = nullptr;
                }
            }
            pAllocator->Free(pSignature);
        }
    }
    Error_1409D5910 CreateRootSignature(const RootSignatureDesc_1409CD340* pDesc, RootSignature_1409CD340** ppSignature);
    Error_1409D5910 CreateSampler(const SamplerDesc_1409D5910& rDesc, ID3D11SamplerState_1409D5910** ppState);   // 0x00000001409D5910
    // iblis: differs this unit's own view of the same device
};

// Works out how each slot of a root signature is bound, and makes its static samplers.
// 0x00000001409CD340
Error_1409D5910 Device_1409CD340::CreateRootSignature(const RootSignatureDesc_1409CD340* pDesc, RootSignature_1409CD340** ppSignature)
{
    unsigned int nRanges = 0;
    for (unsigned int i = 0; i < pDesc->nSlots; ++i)
    {
        const RootSlot_1409CD340* pSlot = &pDesc->pSlots[i];
        switch (pSlot->nType)
        {
        case 0:
            nRanges += pSlot->tTable.nRanges;
            break;
        case 1:
            ++nRanges;
            break;
        }
    }
    Layout_1409CD340 tLayout(pAllocator);
    const unsigned long long nSignatureAt = tLayout.Add<RootSignature_1409CD340>(1);
    const unsigned long long nFirstRangesAt = tLayout.Add<unsigned char>(pDesc->nSlots + 1);
    const unsigned long long nRangesAt = tLayout.Add<BindRange_1409CD340>(nRanges);
    const unsigned long long nSamplersAt = tLayout.Add<BindSampler_1409CD340>(pDesc->nSamplers);
    tLayout.Allocate();
    RootSignature_1409CD340* pSignature = new (tLayout.pMemory + nSignatureAt) RootSignature_1409CD340();
    auto fnDestroy = [this, &pSignature]() { DestroyRootSignature(pSignature); };
    Guard_1409B17F0<decltype(fnDestroy)> tGuard(fnDestroy);
    pSignature->nSlots = pDesc->nSlots;
    pSignature->nRanges = nRanges;
    pSignature->nSamplers = pDesc->nSamplers;
    pSignature->pFirstRanges = tLayout.Get<unsigned char>(pSignature, nFirstRangesAt, pDesc->nSlots + 1);
    pSignature->pRanges = tLayout.Get<BindRange_1409CD340>(pSignature, nRangesAt, nRanges);
    pSignature->pSamplers = tLayout.Get<BindSampler_1409CD340>(pSignature, nSamplersAt, pDesc->nSamplers);
    BindRange_1409CD340* pBind = pSignature->pRanges;
    for (unsigned int i = 0; i < pDesc->nSlots; ++i)
    {
        const RootSlot_1409CD340* pSlot = &pDesc->pSlots[i];
        pSignature->pFirstRanges[i] = (unsigned char)(pBind - pSignature->pRanges);
        switch (pSlot->nType)
        {
        case 0:
        {
            const DescriptorTable_1409CD340* pTable = &pSlot->tTable;
            int nFirst = 0;
            for (unsigned int j = 0; j < pTable->nRanges; ++j)
            {
                const DescriptorRange_1409CD340* pRange = &pTable->pRanges[j];
                switch (pRange->nType)
                {
                case 2:
                    switch (pRange->nVisibility)
                    {
                    case VISIBLE_VERTEX:
                        pSignature->tMasks.nVertexConstants |= RegisterMask_1409CD340(pRange);
                        break;
                    case VISIBLE_HULL:
                        pSignature->tMasks.nHullConstants |= RegisterMask_1409CD340(pRange);
                        break;
                    case VISIBLE_DOMAIN:
                        pSignature->tMasks.nDomainConstants |= RegisterMask_1409CD340(pRange);
                        break;
                    case VISIBLE_GEOMETRY:
                        pSignature->tMasks.nGeometryConstants |= RegisterMask_1409CD340(pRange);
                        break;
                    case VISIBLE_PIXEL:
                        pSignature->tMasks.nPixelConstants |= RegisterMask_1409CD340(pRange);
                        break;
                    case VISIBLE_COMPUTE:
                        pSignature->tMasks.nComputeConstants |= RegisterMask_1409CD340(pRange);
                        break;
                    }
                    pBind->nBinding = g_000000014158F108[pRange->nVisibility];
                    break;
                case 0:
                case 1:
                case 3:
                case 8:
                    switch (pRange->nVisibility)
                    {
                    case VISIBLE_VERTEX:
                        pSignature->tMasks.nVertexResources |= RegisterMask_1409CD340(pRange);
                        break;
                    case VISIBLE_HULL:
                        pSignature->tMasks.nHullResources |= RegisterMask_1409CD340(pRange);
                        break;
                    case VISIBLE_DOMAIN:
                        pSignature->tMasks.nDomainResources |= RegisterMask_1409CD340(pRange);
                        break;
                    case VISIBLE_GEOMETRY:
                        pSignature->tMasks.nGeometryResources |= RegisterMask_1409CD340(pRange);
                        break;
                    case VISIBLE_PIXEL:
                        pSignature->tMasks.nPixelResources |= RegisterMask_1409CD340(pRange);
                        break;
                    case VISIBLE_COMPUTE:
                        pSignature->tMasks.nComputeResources |= RegisterMask_1409CD340(pRange);
                        break;
                    }
                    pBind->nBinding = g_000000014158F058[pRange->nVisibility];
                    break;
                case 4:
                case 5:
                case 6:
                case 9:
                    switch (pRange->nVisibility)
                    {
                    case VISIBLE_PIXEL:
                        pSignature->tMasks.nPixelUnordered |= RegisterMask_1409CD340(pRange);
                        break;
                    case VISIBLE_COMPUTE:
                        pSignature->tMasks.nComputeUnordered |= RegisterMask_1409CD340(pRange);
                        break;
                    }
                    pBind->nBinding = g_000000014158F038[pRange->nVisibility];
                    break;
                case 7:
                    pBind->nBinding = 28;
                    break;
                }
                pBind->nVisibility = pRange->nVisibility;
                pBind->nRegister = pRange->nRegister;
                pBind->nCount = pRange->nCount;
                pBind->nFirst = nFirst;
                ++pBind;
                nFirst += pRange->nCount;
            }
            break;
        }
        case 1:
            pBind->nBinding = bConstantOffsets ? 33 : 32;
            pBind->nVisibility = pSlot->tConstants.nVisibility;
            pBind->nRegister = pSlot->tConstants.nRegister;
            pBind->nCount = 1;
            pBind->nFirst = -1;
            ++pBind;
            break;
        }
    }
    const unsigned char nLast = (unsigned char)(pBind - pSignature->pRanges);
    pSignature->pFirstRanges[pDesc->nSlots] = nLast;
    for (unsigned int i = 0; i < pDesc->nSamplers; ++i)
    {
        const StaticSampler_1409CD340* pStatic = &pDesc->pSamplers[i];
        BindSampler_1409CD340* pSampler = &pSignature->pSamplers[i];
        pSampler->nVisibility = pStatic->nVisibility;
        pSampler->nRegister = pStatic->nRegister;
        const Error_1409D5910 tError = CreateSampler(*(const SamplerDesc_1409D5910*)pStatic->aDesc, &pSampler->pState);
        if (tError.nCode)
            return tError;
    }
    *ppSignature = pSignature;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
