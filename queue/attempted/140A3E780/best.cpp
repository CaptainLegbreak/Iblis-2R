// iblis: std:c++17
// pm_dx11::Device::CreateHeap: allocates a heap record (with the device's extra per-heap bytes after it), stamps it
// with a new id and the description, and lets the device's create callback make the native heap. On success the
// record is handed out; otherwise the guard gives the record back and the failure is logged.
#include <new>
#include <intrin.h>

struct Error_140A48600
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_140A48600() {}
    explicit Error_140A48600(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

struct IAllocator_140A3E780
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

struct Context_140A48CC0;
struct Item_140A48CC0;
struct Guard_140A48CC0
{
    Context_140A48CC0* pContext;            // 0x00
    Item_140A48CC0** ppItem;                // 0x08
    bool bActive;                           // 0x10

    ~Guard_140A48CC0();                     // 0x0000000140A48CC0
};

// the last heap id
extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct HeapDesc_140A3E780
{
    unsigned char nType;                    // 0x00
    unsigned char nKind;                    // 0x01
    int nValue;                             // 0x04
    unsigned long long nData;               // 0x08
};

struct Item_140A48CC0
{
    int nId = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    void* pUser = nullptr;                  // 0x08
    void* pKey = nullptr;                   // 0x10
    char* pText = nullptr;                  // 0x18
    unsigned long long nTextSize = 0;       // 0x20
    long long nTextCapacity = 0;            // 0x28
    unsigned int nType : 2;                 // 0x30
    unsigned int nKind : 4;
    unsigned int nRest : 26;
    int nValue;                             // 0x34
    unsigned long long nData;               // 0x38

    void SetDesc(const HeapDesc_140A3E780& rDesc)
    {
        nType = rDesc.nType;
        nKind = rDesc.nKind;
        nValue = rDesc.nValue;
        nData = rDesc.nData;
    }
};

struct Device_140A3E780;
typedef void* (*CreateHeapFn_140A3E780)(Device_140A3E780* pDevice, const HeapDesc_140A3E780* pDesc, void** ppUser);

struct Device_140A3E780
{
    char unk000[0x10];
    IAllocator_140A3E780* pAllocator;       // 0x10
    char unk018[0x2B8 - 0x18];
    CreateHeapFn_140A3E780 pfnCreateHeap;   // 0x2B8
    void* pfnReleaseHeap;                   // 0x2C0
    unsigned int nHeapExtra;                // 0x2C8

    Error_140A48600 CreateHeap(const HeapDesc_140A3E780& rDesc, Item_140A48CC0** ppHeap);
    Error_140A48600 sub_0000000140A15620(int nSeverity, const char* szFunction, Error_140A48600 tError, const char* szFormat, ...);   // 0x0000000140A15620
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// 0x0000000140A3E780
Error_140A48600 Device_140A3E780::CreateHeap(const HeapDesc_140A3E780& rDesc, Item_140A48CC0** ppHeap)
{
    Item_140A48CC0* pItem = new (pAllocator->Allocate((unsigned long long)nHeapExtra + sizeof(Item_140A48CC0), 0x10)) Item_140A48CC0();
    Guard_140A48CC0 tGuard = { (Context_140A48CC0*)this, &pItem, true };
    if (nHeapExtra)
        pItem->pUser = pItem + 1;
    pItem->SetDesc(rDesc);
    if (pfnCreateHeap)
    {
        void* pKey = pfnCreateHeap(this, &rDesc, pItem ? &pItem->pUser : nullptr);
        if (pKey)
        {
            tGuard.bActive = false;
            pItem->pKey = pKey;
            *ppHeap = pItem;
            return Error_140A48600(0);
        }
    }
    return sub_0000000140A15620(2, "pm_dx11::Device::CreateHeap", Error_140A48600(1), "AllocateHeapMemory Failed");
}
