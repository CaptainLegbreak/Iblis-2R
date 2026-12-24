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

extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct IUnknown_140A3E2F0
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct ID3D11Query_140A3E2F0 : IUnknown_140A3E2F0
{
};

// D3D11_QUERY_DESC
struct D3D11_QUERY_DESC_140A3E2F0
{
    int Query;                          // 0x00 (D3D11_QUERY_EVENT = 0)
    unsigned int MiscFlags;             // 0x04
};

struct ID3D11Device_140A3E2F0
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
    virtual long CreateQuery(const D3D11_QUERY_DESC_140A3E2F0* pQueryDesc, ID3D11Query_140A3E2F0** ppQuery);   // 0xC0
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

struct Error_140A48600
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_140A48600() {}
    explicit Error_140A48600(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

inline void SetError_140A48600(Error_140A48600* pError, long hResult)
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
inline Error_140A48600 MakeError_140A48600(long hResult)
{
    Error_140A48600 tError;
    SetError_140A48600(&tError, hResult);
    return tError;
}

// The arrays of queries, as 0x140A48E30 spells them
struct Ptr_140A48E30 { void* p; };
struct Array { Ptr_140A48E30* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; };
void sub_0000000140A48E30(Array* self, unsigned long long size);   // 0x0000000140A48E30

// An array whose constructor is the out-of-line three-pointer clear at 0x14009A980
struct QueryList_140A3E950 : Array
{
    QueryList_140A3E950();   // 0x000000014009A980
    // iblis: differs 0x14009A980 is the three-pointer clear, called here as this list's constructor
};

struct ExtraList_140A3E950 : Array
{
    ExtraList_140A3E950()
    {
        data = nullptr;
        size = 0;
        capacity = 0;
        notOwned = 0;
    }
};

// The occlusion query pool: the next id, its kind, two lists of queries and one more list
struct OcclusionQueryPool_140A3E950
{
    long nId = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    unsigned char nKind = 4;                // 0x04
    QueryList_140A3E950 aQueries[2];        // 0x08
    ExtraList_140A3E950 tExtra;             // 0x38

    OcclusionQueryPool_140A3E950() = default;
};

struct PoolDesc_140A3E950
{
    unsigned char nKind;                    // 0x00
    unsigned int nCount;                    // 0x04
};

extern const int g_0000000141670EE8[];   // 0x0000000141670EE8

struct Pool_140A429E0;
struct Node_140A429E0;
void sub_0000000140A429E0(Pool_140A429E0* pPool, Node_140A429E0* pNode);   // 0x0000000140A429E0

struct Device_140A3E950
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char unk018[0x58 - 0x18];
    ID3D11Device_140A3E2F0* pDevice;    // 0x058

    Error_140A48600 CreateOcclusionQueryPool(const PoolDesc_140A3E950* pDesc, OcclusionQueryPool_140A3E950** ppPool);
    Error_140A48600 sub_0000000140A15620(int nSeverity, const char* szFunction, Error_140A48600 tError, const char* szFormat, ...);   // 0x0000000140A15620
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A24400
{
    F tFunc;
    bool bActive;

    Guard_140A24400(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A24400()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx11::Device::CreateOcclusionQueryPool: a pool with the next id and, for each of its two query kinds, the
// description's count of queries; on failure it reports and destroys the pool.
// 0x0000000140A3E950
Error_140A48600 Device_140A3E950::CreateOcclusionQueryPool(const PoolDesc_140A3E950* pDesc, OcclusionQueryPool_140A3E950** ppPool)
{
    OcclusionQueryPool_140A3E950* pPool = new (pAllocator->Allocate(sizeof(OcclusionQueryPool_140A3E950), 8)) OcclusionQueryPool_140A3E950();
    auto tClean = [&] { sub_0000000140A429E0((Pool_140A429E0*)this, (Node_140A429E0*)pPool); };
    Guard_140A24400<decltype(tClean)> tGuard(tClean);
    for (unsigned int i = 0; i < 2; ++i)
    {
        D3D11_QUERY_DESC_140A3E2F0 tQueryDesc;
        tQueryDesc.Query = g_0000000141670EE8[i];
        tQueryDesc.MiscFlags = 0;
        sub_0000000140A48E30(&pPool->aQueries[i], pDesc->nCount);
        for (Ptr_140A48E30* pQuery = pPool->aQueries[i].data, *pEnd = pQuery + pPool->aQueries[i].size; pQuery != pEnd; ++pQuery)
        {
            const long hCreate = pDevice->CreateQuery(&tQueryDesc, (ID3D11Query_140A3E2F0**)&pQuery->p);
            if (hCreate < 0)
            {
                long hResult = hCreate;
                if (hResult == (long)0x887A0005)
                    hResult = pDevice->GetDeviceRemovedReason();
                return sub_0000000140A15620(2, "pm_dx11::Device::CreateOcclusionQueryPool", MakeError_140A48600(hResult), "CreateQuery(%s) Failed", "Occlusion");
            }
        }
    }
    pPool->nKind = pDesc->nKind;
    sub_0000000140A48E30(&pPool->tExtra, pDesc->nCount);
    *ppPool = pPool;
    tGuard.Dismiss();
    return Error_140A48600(0);
}
