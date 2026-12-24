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

struct IUnknown_1409CB600
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct ID3D11Query_1409CB600 : IUnknown_1409CB600
{
};

// D3D11_QUERY_DESC
struct D3D11_QUERY_DESC_1409CB600
{
    int Query;                          // 0x00 (D3D11_QUERY_EVENT = 0)
    unsigned int MiscFlags;             // 0x04
};

struct ID3D11Device_1409CB600
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual long CreateQuery(const D3D11_QUERY_DESC_1409CB600* pQueryDesc, ID3D11Query_1409CB600** ppQuery);   // 0xC0
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual long GetDeviceRemovedReason();   // 0x138
};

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

// The arrays of queries, as 0x1409D6140 spells them
struct Ptr_1409D6140 { void* p; };
struct Array { Ptr_1409D6140* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; };
void sub_00000001409D6140(Array* self, unsigned long long size);   // 0x00000001409D6140

// An array whose constructor is the out-of-line three-pointer clear at 0x14008A280
struct QueryList_1409CBC60 : Array
{
    QueryList_1409CBC60();   // 0x000000014008A280
    // iblis: differs 0x14008A280 is the three-pointer clear, called here as this list's constructor
};

struct ExtraList_1409CBC60 : Array
{
    ExtraList_1409CBC60()
    {
        data = nullptr;
        size = 0;
        capacity = 0;
        notOwned = 0;
    }
};

// The occlusion query pool: the next id, its kind, two lists of queries and one more list
struct OcclusionQueryPool_1409CBC60
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    unsigned char nKind = 4;                // 0x04
    QueryList_1409CBC60 aQueries[2];        // 0x08
    ExtraList_1409CBC60 tExtra;             // 0x38

    OcclusionQueryPool_1409CBC60() = default;
};

struct PoolDesc_1409CBC60
{
    unsigned char nKind;                    // 0x00
    unsigned int nCount;                    // 0x04
};

extern const int g_000000014158F078[];   // 0x000000014158F078

struct Pool_1409CFCF0;
struct Node_1409CFCF0;
void sub_00000001409CFCF0(Pool_1409CFCF0* pPool, Node_1409CFCF0* pNode);   // 0x00000001409CFCF0

struct Device_1409CBC60
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char unk018[0x58 - 0x18];
    ID3D11Device_1409CB600* pDevice;    // 0x058

    Error_1409D5910 CreateOcclusionQueryPool(const PoolDesc_1409CBC60* pDesc, OcclusionQueryPool_1409CBC60** ppPool);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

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

// pm_dx11::Device::CreateOcclusionQueryPool: a pool with the next id and, for each of its two query kinds, the
// description's count of queries; on failure it reports and destroys the pool.
// 0x00000001409CBC60
Error_1409D5910 Device_1409CBC60::CreateOcclusionQueryPool(const PoolDesc_1409CBC60* pDesc, OcclusionQueryPool_1409CBC60** ppPool)
{
    OcclusionQueryPool_1409CBC60* pPool = new (pAllocator->Allocate(sizeof(OcclusionQueryPool_1409CBC60), 8)) OcclusionQueryPool_1409CBC60();
    auto tClean = [&] { sub_00000001409CFCF0((Pool_1409CFCF0*)this, (Node_1409CFCF0*)pPool); };
    Guard_1409B17F0<decltype(tClean)> tGuard(tClean);
    for (unsigned int i = 0; i < 2; ++i)
    {
        D3D11_QUERY_DESC_1409CB600 tQueryDesc;
        tQueryDesc.Query = g_000000014158F078[i];
        tQueryDesc.MiscFlags = 0;
        sub_00000001409D6140(&pPool->aQueries[i], pDesc->nCount);
        for (Ptr_1409D6140* pQuery = pPool->aQueries[i].data, *pEnd = pQuery + pPool->aQueries[i].size; pQuery != pEnd; ++pQuery)
        {
            const long hCreate = pDevice->CreateQuery(&tQueryDesc, (ID3D11Query_1409CB600**)&pQuery->p);
            if (hCreate < 0)
            {
                long hResult = hCreate;
                if (hResult == (long)0x887A0005)
                    hResult = pDevice->GetDeviceRemovedReason();
                return sub_00000001409A2A10(2, "pm_dx11::Device::CreateOcclusionQueryPool", MakeError_1409D5910(hResult), "CreateQuery(%s) Failed", "Occlusion");
            }
        }
    }
    pPool->nKind = pDesc->nKind;
    sub_00000001409D6140(&pPool->tExtra, pDesc->nCount);
    *ppPool = pPool;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
