#include "D2R/Allocator.h"
// Fills a message with the graphics adapter: its name, vendor and device numbers, driver version and video memory in gigabytes.

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    static void* operator new(size_t, void* pWhere) noexcept { return pWhere; }

    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

// assigns from text and length
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the string assign, as the other units declare it; the operator= name comes from a wrong address comment in one unit

struct AdapterInfo_140C99EB0
{
    const char* szName;                     // 0x00
    unsigned long long nDriver;             // 0x08
    unsigned short nVendor;                 // 0x10
    unsigned short nDevice;                 // 0x12
    char unk0x14[0x3C];
};
struct Memory_140C99EB0
{
    unsigned long long nTotal;              // 0x00
    unsigned long long n08;                 // 0x08
    char unk0x10[0x20];
};
struct Interface_141D0B640;
struct Interface_141D0B640_VTable
{
    void* unk0x000[0x178 / 8];
    const Memory_140C99EB0& (*Slot178)(Interface_141D0B640* pThis, Memory_140C99EB0* pOut);   // 0x178
    void* unk0x180[(0x3D8 - 0x180) / 8];
    void* (*Slot3D8)(Interface_141D0B640* pThis);                                         // 0x3D8
};
struct Interface_141D0B640
{
    Interface_141D0B640_VTable* vtbl;       // 0x00
};
struct Interface_141D0B638;
struct Interface_141D0B638_VTable
{
    void* unk0x000[0x68 / 8];
    const AdapterInfo_140C99EB0& (*Slot068)(Interface_141D0B638* pThis, void* pAdapter);   // 0x68
};
struct Interface_141D0B638
{
    Interface_141D0B638_VTable* vtbl;       // 0x00
};
extern Interface_141D0B640* g_0000000141D0B640;   // 0x0000000141D0B640
extern Interface_141D0B638* g_0000000141D0B638;   // 0x0000000141D0B638

struct Message_140C99EB0
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nVendor;                   // 0x18
    unsigned int nDevice;                   // 0x1C
    ProtoString_1413B9650* pName;           // 0x20
    unsigned long long nDriver;             // 0x28
    float fMemory;                          // 0x30

    void set_name(const char* pValue)
    {
        aHasBits[0] |= 4;
        if (pName == g_0000000141DEAF58)
            pName = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
        sub_0000000140069E00(pName, pValue, *pValue ? strlen(pValue) : 0);
    }
    void set_vendor(unsigned int nValue) { aHasBits[0] |= 1; nVendor = nValue; }
    void set_device(unsigned int nValue) { aHasBits[0] |= 2; nDevice = nValue; }
    void set_driver(unsigned long long nValue) { aHasBits[0] |= 8; nDriver = nValue; }
    void set_memory(float fValue) { aHasBits[0] |= 0x10; fMemory = fValue; }
};

// 0x0000000140C99EB0
void sub_0000000140C99EB0(Message_140C99EB0* pMessage)
{
    void* pAdapter = g_0000000141D0B640->vtbl->Slot3D8(g_0000000141D0B640);
    if (!pAdapter)
        return;
    auto pfnDescribe = g_0000000141D0B638->vtbl->Slot068;
    AdapterInfo_140C99EB0 tInfo = pfnDescribe(g_0000000141D0B638, pAdapter);
    Memory_140C99EB0 tOut;
    Memory_140C99EB0 tMemory = g_0000000141D0B640->vtbl->Slot178(g_0000000141D0B640, &tOut);
    pMessage->set_name(tInfo.szName);
    pMessage->set_vendor(tInfo.nVendor);
    pMessage->set_device(tInfo.nDevice);
    pMessage->set_driver(tInfo.nDriver);
    pMessage->set_memory((float)tMemory.nTotal * (1.0f / (1024 * 1024 * 1024)));
}
