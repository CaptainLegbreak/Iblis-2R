#include <string.h>
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct ErrorInfo_0000000140A2D530
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct IAllocator_140A24400
{
    virtual void Slot00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);                                               // 0x20
};

struct IUnknown_140A24400
{
    virtual long QueryInterface(const void* riid, void** ppv);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct ID3D12Device_140A24400
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual int CreateCommandAllocator(int nType, const void* riid, void** ppAllocator);   // 0x48
};

// A command pool: its id and the D3D12 command allocator.
struct CmdPool_140A24400
{
    int nId;                                // 0x00
    int nPad;
    IUnknown_140A24400* pAllocator;         // 0x08
    CmdPool_140A24400() : nId(0), nPad(0), pAllocator(nullptr) {}
};

struct CmdPoolDesc_140A24400
{
    char pad00[8];
    unsigned int nQueue;                    // 0x08
};

extern const int g_0000000141670710[];   // 0x0000000141670710
extern const char g_0000000141766680[];   // 0x0000000141766680
extern long volatile g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct Device_0000000140A2D530
{
    char pad00[0x10];
    IAllocator_140A24400* pAllocator;       // 0x10
    char pad18[0x68 - 0x18];
    ID3D12Device_140A24400* pD3D;           // 0x68

    ErrorInfo_0000000140A2D530 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    ErrorInfo_0000000140A2D530 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A2D530 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A2D530 CreateCmdPool(const CmdPoolDesc_140A24400* pDesc, CmdPool_140A24400** ppPool);
};

// Owns a pool until it is handed out: frees its allocator and its memory otherwise.
struct PoolHolder_140A24400
{
    CmdPool_140A24400* pPool;
    Device_0000000140A2D530* pDevice;

    ~PoolHolder_140A24400()
    {
        if (pPool)
        {
            if (pPool->pAllocator)
            {
                pPool->pAllocator->Release();
                pPool->pAllocator = nullptr;
            }
            pDevice->pAllocator->Free(pPool);
        }
    }
};

// pm_dx12::Device::CreateCmdPool: makes a pool with the next id and a D3D12 command allocator for the queue type;
// on failure reports it and frees the pool.
// 0x0000000140A24400
ErrorInfo_0000000140A2D530 Device_0000000140A2D530::CreateCmdPool(const CmdPoolDesc_140A24400* pDesc, CmdPool_140A24400** ppPool)
{
    CmdPool_140A24400* pNew = static_cast<CmdPool_140A24400*>(pAllocator->Allocate(sizeof(CmdPool_140A24400), 8));
    pNew->CmdPool_140A24400::CmdPool_140A24400();
    pNew->nId = _InterlockedIncrement(&g_0000000141D0B0CC);
    pNew->pAllocator = nullptr;
    PoolHolder_140A24400 tHolder = { pNew, this };
    int hResult = pD3D->CreateCommandAllocator(g_0000000141670710[pDesc->nQueue], g_0000000141766680, reinterpret_cast<void**>(&pNew->pAllocator));
    if (hResult < 0)
        return sub_0000000140A15620(2, "pm_dx12::Device::CreateCmdPool", sub_0000000140A222E0(hResult), "CreateCommandAllocator Failed");
    *ppPool = tHolder.pPool;
    tHolder.pPool = nullptr;
    return { 0, 0, 0 };
}
