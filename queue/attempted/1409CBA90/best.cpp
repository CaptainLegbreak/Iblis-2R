// iblis: std:c++17
// pm_dx11::Device::CreateHeap: allocates a heap record (with the device's extra per-heap bytes after it), stamps it
// with a new id and the description, and lets the device's create callback make the native heap. On success the
// record is handed out; otherwise the guard gives the record back and the failure is logged.
#include <new>
#include <intrin.h>

struct Error_1409D5910
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_1409D5910() {}
    explicit Error_1409D5910(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

struct IAllocator_1409CBA90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

struct Context_1409D5FD0;
struct Item_1409D5FD0;
struct Guard_1409D5FD0
{
    Context_1409D5FD0* pContext;            // 0x00
    Item_1409D5FD0** ppItem;                // 0x08
    bool bActive;                           // 0x10

    ~Guard_1409D5FD0();                     // 0x00000001409D5FD0
};

// the last heap id
extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

struct HeapDesc_1409CBA90
{
    unsigned char nType;                    // 0x00
    unsigned char nKind;                    // 0x01
    int nValue;                             // 0x04
    unsigned long long nData;               // 0x08
};

struct Item_1409D5FD0
{
    int nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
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

    void SetDesc(const HeapDesc_1409CBA90& rDesc)
    {
        nType = rDesc.nType;
        nKind = rDesc.nKind;
        nValue = rDesc.nValue;
        nData = rDesc.nData;
    }
};

struct Device_1409CBA90;
typedef void* (*CreateHeapFn_1409CBA90)(Device_1409CBA90* pDevice, const HeapDesc_1409CBA90* pDesc, void** ppUser);

struct Device_1409CBA90
{
    char unk000[0x10];
    IAllocator_1409CBA90* pAllocator;       // 0x10
    char unk018[0x2B8 - 0x18];
    CreateHeapFn_1409CBA90 pfnCreateHeap;   // 0x2B8
    void* pfnReleaseHeap;                   // 0x2C0
    unsigned int nHeapExtra;                // 0x2C8

    Error_1409D5910 CreateHeap(const HeapDesc_1409CBA90& rDesc, Item_1409D5FD0** ppHeap);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// 0x00000001409CBA90
Error_1409D5910 Device_1409CBA90::CreateHeap(const HeapDesc_1409CBA90& rDesc, Item_1409D5FD0** ppHeap)
{
    Item_1409D5FD0* pItem = new (pAllocator->Allocate((unsigned long long)nHeapExtra + sizeof(Item_1409D5FD0), 0x10)) Item_1409D5FD0();
    Guard_1409D5FD0 tGuard = { (Context_1409D5FD0*)this, &pItem, true };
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
            return Error_1409D5910(0);
        }
    }
    return sub_00000001409A2A10(2, "pm_dx11::Device::CreateHeap", Error_1409D5910(1), "AllocateHeapMemory Failed");
}
