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

inline long NextId_1409CF5B0()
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

// D3D11_QUERY_DESC
struct D3D11_QUERY_DESC_1409CF5B0
{
    int Query;                          // 0x00
    unsigned int MiscFlags;             // 0x04

    explicit D3D11_QUERY_DESC_1409CF5B0(int nQuery, unsigned int nMiscFlags = 0) : Query(nQuery), MiscFlags(nMiscFlags) {}
};

struct ID3D11Device_1409CF5B0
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
    virtual long CreateQuery(const D3D11_QUERY_DESC_1409CF5B0* pDesc, IUnknown_1409CB600** ppQuery);   // 0xC0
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

struct Ptr_1409D6140
{
    IUnknown_1409CB600* p;
};
struct Array
{
    Ptr_1409D6140* data = nullptr;               // 0x00
    unsigned long long size = 0;                 // 0x08
    unsigned long long capacity : 63;            // 0x10
    unsigned long long notOwned : 1;

    Array() : capacity(0), notOwned(0) {}
    Ptr_1409D6140* begin() { return data; }
    Ptr_1409D6140* end() { return data + size; }
};
void sub_00000001409D6140(Array* self, unsigned long long size);   // 0x00000001409D6140

struct QueryPoolDesc_1409CF5B0
{
    unsigned char nType;                // 0x00
    unsigned int nCount;                // 0x04
};

// A frame's queries: one for the clock's frequency and two time stamps for each entry
struct TimestampQueryPool_1409CF5B0
{
    long nId = NextId_1409CF5B0();            // 0x00
    unsigned char nType = 4;            // 0x04
    Array tTimestamps;                  // 0x08
    Array tDisjoints;                   // 0x20
};

struct Owner_1409D00B0;
struct Node_1409D00B0;
void sub_00000001409D00B0(Owner_1409D00B0* pThis, Node_1409D00B0* pNode);   // 0x00000001409D00B0

struct Device_1409CF5B0
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char unk018[0x58 - 0x18];
    ID3D11Device_1409CF5B0* pDevice;    // 0x058

    __forceinline Error_1409D5910 MakeResult(long hResult)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return MakeError_1409D5910(hResult);
    }
    Error_1409D5910 CreateTimestampQueryPool(const QueryPoolDesc_1409CF5B0* pDesc, TimestampQueryPool_1409CF5B0** ppPool);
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

// pm_dx11::Device::CreateTimestampQueryPool: the queries that time a frame's passes; on failure it reports and
// destroys the pool.
// 0x00000001409CF5B0
Error_1409D5910 Device_1409CF5B0::CreateTimestampQueryPool(const QueryPoolDesc_1409CF5B0* pDesc, TimestampQueryPool_1409CF5B0** ppPool)
{
    TimestampQueryPool_1409CF5B0* pPool = new (pAllocator->Allocate(sizeof(TimestampQueryPool_1409CF5B0), 8)) TimestampQueryPool_1409CF5B0();
    auto tClean = [this, &pPool] { sub_00000001409D00B0((Owner_1409D00B0*)this, (Node_1409D00B0*)pPool); };
    Guard_1409B17F0<decltype(tClean)> tGuard(tClean);
    D3D11_QUERY_DESC_1409CF5B0 tDisjointDesc(3);
    pPool->nType = pDesc->nType;
    sub_00000001409D6140(&pPool->tDisjoints, pDesc->nCount);
    for (Ptr_1409D6140& tDisjoint : pPool->tDisjoints)
    {
        const long hResult = pDevice->CreateQuery(&tDisjointDesc, &tDisjoint.p);
        if (hResult < 0)
        {
            return sub_00000001409A2A10(2, "pm_dx11::Device::CreateTimestampQueryPool", MakeResult(hResult), "CreateQuery(%s) Failed", "Disjoint");
        }
    }
    D3D11_QUERY_DESC_1409CF5B0 tTimestampDesc(2);
    sub_00000001409D6140(&pPool->tTimestamps, pDesc->nCount * 2);
    for (Ptr_1409D6140& tQuery : pPool->tTimestamps)
    {
        const long hResult = pDevice->CreateQuery(&tTimestampDesc, &tQuery.p);
        if (hResult < 0)
        {
            return sub_00000001409A2A10(2, "pm_dx11::Device::CreateTimestampQueryPool", MakeResult(hResult), "CreateQuery(%s) Failed", "Timestamp");
        }
    }
    *ppPool = pPool;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
