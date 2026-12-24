#include <intrin.h>
#include <new>

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* SRWLock);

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

struct ID3D11DeviceContext_140A3E2F0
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
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Begin(void* pAsync);   // 0xD8
    virtual void End(void* pAsync);     // 0xE0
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

// The fence's two buffers are freed by 0x140A3D6F0 (as that unit spells the object)
struct Object_140A3D6F0;
void sub_0000000140A3D6F0(Object_140A3D6F0* pObject);   // 0x0000000140A3D6F0

struct Buffer_140A3E2F0
{
    void* pData;                        // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10 (negative: storage not owned)

    Buffer_140A3E2F0() : pData(nullptr), nCount(0), nCapacity(0) {}
};

// A CPU fence: the next id and a D3D11 event query
struct CpuFence_140A3E2F0
{
    long nId = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    ID3D11Query_140A3E2F0* pQuery = nullptr;   // 0x08
    int nState = 0;                     // 0x10
    Buffer_140A3E2F0 tEntries;          // 0x18
    Buffer_140A3E2F0 tExtra;            // 0x30

    CpuFence_140A3E2F0() = default;
};

struct Device_140A3E2F0
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char unk018[0x30 - 0x18];
    char tLock[8];                      // 0x030 (SRWLOCK)
    char unk038[0x58 - 0x38];
    ID3D11Device_140A3E2F0* pDevice;    // 0x058
    char unk060[0x80 - 0x60];
    ID3D11DeviceContext_140A3E2F0* pContext;   // 0x080
    char unk088[0x4D8 - 0x88];
    bool bDeferred;                     // 0x4D8

    Error_140A48600 CreateCpuFence(void* pUnused, CpuFence_140A3E2F0** ppFence);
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

static inline void Delete_140A3E2F0(IAllocator_415AEB00* pAllocator, CpuFence_140A3E2F0* pFence)
{
    sub_0000000140A3D6F0(reinterpret_cast<Object_140A3D6F0*>(pFence));
    pAllocator->Free(pFence);
}

// pm_dx11::Device::CreateCpuFence: makes a fence with the next id and an event query; on an immediate context it
// ends the query at once. On failure it reports and frees the fence.
// 0x0000000140A3E2F0
Error_140A48600 Device_140A3E2F0::CreateCpuFence(void* pUnused, CpuFence_140A3E2F0** ppFence)
{
    CpuFence_140A3E2F0* pNew = new (pAllocator->Allocate(sizeof(CpuFence_140A3E2F0), 8)) CpuFence_140A3E2F0();
    auto tClean = [&]
    {
        if (pNew)
        {
            if (pNew->pQuery)
            {
                pNew->pQuery->Release();
                pNew->pQuery = nullptr;
            }
            Delete_140A3E2F0(pAllocator, pNew);
        }
    };
    Guard_140A24400<decltype(tClean)> tGuard(tClean);
    D3D11_QUERY_DESC_140A3E2F0 tDesc = {};
    const long hCreate = pDevice->CreateQuery(&tDesc, &pNew->pQuery);
    if (hCreate < 0)
    {
        long hResult = hCreate;
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return sub_0000000140A15620(2, "pm_dx11::Device::CreateCpuFence", MakeError_140A48600(hResult), "CreateQuery Failed");
    }
    if (!bDeferred)
    {
        AcquireSRWLockExclusive(tLock);
        pContext->End(pNew->pQuery);
        ReleaseSRWLockExclusive(tLock);
    }
    *ppFence = pNew;
    tGuard.Dismiss();
    return Error_140A48600(0);
}
