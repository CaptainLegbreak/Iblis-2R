// pm_dx12::CmdListImpl<pm_dx12::ComputeCmdListTraits>'s constructor: the descriptor streams, one descriptor binder each for
// graphics and compute, the bound resources and the pipeline state, then a null descriptor for each binder.
#include <new>

struct ErrorInfo_0000000140A31210
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04

    ErrorInfo_0000000140A31210() {}
    ErrorInfo_0000000140A31210(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};

struct Entry
{
    unsigned long long index;
};
struct Slice
{
    char* data;
    Entry* entry;
};
struct Arena
{
    char prefix[0xB8];
    char* first;                            // 0xB8
    char* second;                           // 0xC0
    char padC8[0x30];
    unsigned stride;                        // 0xF8

    Entry* sub_0000000140A16F60(unsigned nIndex, unsigned nCount, const char* szName);   // 0x0000000140A16F60
    void sub_0000000140A20E90();            // 0x0000000140A20E90
};

struct Array_A16C60
{
    unsigned long long* data;
    unsigned long long size;
    unsigned long long capacity : 63;
    unsigned long long notOwned : 1;

    Array_A16C60() : data(nullptr), size(0), capacity(0), notOwned(0) {}
};
void sub_0000000140A16C60(Array_A16C60* self, unsigned long long required);   // 0x0000000140A16C60

struct StreamPage;
struct DescriptorStream
{
    Arena* pHeap;                           // 0x00
    StreamPage* pFull;                      // 0x08
    StreamPage* pPage;                      // 0x10
    Arena* pArena;                          // 0x18

    DescriptorStream(Arena* p, Arena* a) : pHeap(p), pFull(nullptr), pPage(nullptr), pArena(a) {}
};

struct DescriptorBinder
{
    void* pUnk00;                           // 0x00
    void* pUnk08;                           // 0x08
    void* pUnk10;                           // 0x10
    Arena* pArena;                          // 0x18
    DescriptorStream* pSamplers;            // 0x20
    DescriptorStream* pViews;               // 0x28
    void* pTables;                          // 0x30
    int nTables;                            // 0x38
    Array_A16C60 tHandles;                  // 0x40
    Slice tNull;                            // 0x58
    void* pRanges;                          // 0x68
    int nRanges;                            // 0x70

    DescriptorBinder(Arena* p, DescriptorStream* s, DescriptorStream* v)
        : pUnk00(nullptr), pUnk08(nullptr), pUnk10(nullptr), pArena(p), pSamplers(s), pViews(v), pTables(nullptr), nTables(0),
          pRanges(nullptr), nRanges(0)
    {
        sub_0000000140A16C60(&tHandles, 0x400);
    }
    ErrorInfo_0000000140A31210 Init(unsigned nIndex)
    {
        Arena* p = pArena;
        Entry* pEntry = p->sub_0000000140A16F60(nIndex, 1, "Transient CBV descriptors");
        if (!pEntry)
        {
            p->sub_0000000140A20E90();
            pEntry = p->sub_0000000140A16F60(nIndex, 1, "Transient CBV descriptors");
            if (!pEntry)
                return ErrorInfo_0000000140A31210(2, 0, 0);
        }
        tNull.data = p->first + p->stride * pEntry->index;
        tNull.entry = pEntry;
        return ErrorInfo_0000000140A31210(0, 0, 0);
    }
};

struct D2Pair140956170Strc
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};
struct D2Object140956170Strc
{
    void* p0;                               // 0x00
    unsigned char b8;                       // 0x08
    char pad0x09[0x10 - 0x09];
    short n10;                              // 0x10
    void* p18;                              // 0x18
    D2Pair140956170Strc tPair;              // 0x20

    D2Object140956170Strc();                // 0x0000000140956170
};

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141766260[];   // 0x0000000141766260
extern const char g_0000000141766248[];   // 0x0000000141766248

struct Device_140A38210
{
    char pad00[0x10];
    void* pAllocator;                       // 0x10
    void* pUnk18;                           // 0x18
};
struct Owner_140A38210
{
    void* pUnk00;
    Device_140A38210* pDevice;              // 0x08
    char pad10[0x4C0];
    char tHeap[0x308];                      // 0x4D0
    char tSamplers[0x100];                  // 0x7D8
    char tDescriptors[0x100];               // 0x8D8
    char tViews[0x100];                     // 0x9D8
};

struct Child_140A38210
{
    const void* pVtbl;                      // 0x00
    Device_140A38210* pDevice;              // 0x08
    void* pAllocator;                       // 0x10
    void* pUnk18;                           // 0x18

    Child_140A38210(Device_140A38210* p) : pVtbl(g_00000001417320E0), pDevice(p), pAllocator(p->pAllocator), pUnk18(p->pUnk18) {}
    ErrorInfo_0000000140A31210 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A31210 tInfo, const char* szWhat);   // 0x0000000140A15620
};

struct Commands_140A38210
{
    const void* pVtbl;                      // 0x00
    Owner_140A38210* pOwner;                // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    bool b30;                               // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40, not set here
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70

    Commands_140A38210(Owner_140A38210* p)
        : pVtbl(g_0000000141766260), pOwner(p), p10(nullptr), p18(nullptr), p20(nullptr), p28(nullptr), b30(false), p38(nullptr),
          p48(nullptr), p50(nullptr), p58(nullptr), p60(nullptr), p68(nullptr), p70(nullptr)
    {
    }
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Tail_140A38210
{
    void* p0;                               // 0x00
    unsigned char b8;                       // 0x08
    char pad09[0x10 - 0x09];
    short n10;                              // 0x10
    void* p18;                              // 0x18
    int n20;                                // 0x20
    char pad24[0x28 - 0x24];
    short n28;                              // 0x28
    void* p30;                              // 0x30
    bool b38;                               // 0x38
    char pad39[0x40 - 0x39];
    short n40;                              // 0x40
    bool b42;                               // 0x42

    Tail_140A38210() : p0(nullptr), b8(15), n10(0), p18(nullptr), n20(0), n28(0), p30(nullptr), b38(false), n40(0), b42(false) {}
};
struct Pool_140A38210
{
    int nCount;                             // 0x000
    char aItems[8][0x30];                   // 0x008
    __forceinline D2Object140956170Strc* At(int i) { return (D2Object140956170Strc*)aItems[i]; }
    Tail_140A38210 tTail;                   // 0x188

    Pool_140A38210() : nCount(0) { D2Object140956170Strc* p = (D2Object140956170Strc*)aItems; for (unsigned long long n = 8; n; --n) { D2Object140956170Strc* q = p++; new (q) D2Object140956170Strc(); } }
};

struct DeviceChild_140A38210 : Child_140A38210
{
    DeviceChild_140A38210(Device_140A38210* p) : Child_140A38210(p) { pVtbl = g_0000000141766248; }
};

struct CmdListImpl_140A38210 : DeviceChild_140A38210
{
    Commands_140A38210 tCommands;           // 0x20
    DescriptorStream tSamplers;             // 0x98
    DescriptorStream tViews;                // 0xB8
    DescriptorBinder tGraphics;             // 0xD8
    DescriptorBinder tCompute;              // 0x150
    Pool_140A38210 tPool;                   // 0x1C8

    CmdListImpl_140A38210(Owner_140A38210* pOwner);
};

// 0x0000000140A38210
CmdListImpl_140A38210::CmdListImpl_140A38210(Owner_140A38210* pOwner)
    : DeviceChild_140A38210(pOwner->pDevice), tCommands(pOwner),
      tSamplers((Arena*)&pOwner->tHeap, (Arena*)&pOwner->tSamplers), tViews((Arena*)&pOwner->tHeap, (Arena*)&pOwner->tViews),
      tGraphics((Arena*)&pOwner->tDescriptors, &tSamplers, &tViews), tCompute((Arena*)&pOwner->tDescriptors, &tSamplers, &tViews)
{
    ErrorInfo_0000000140A31210 tError = tGraphics.Init(0x62);
    if (tError.nKind)
        sub_0000000140A15620(2, "pm_dx12::CmdListImpl<struct pm_dx12::ComputeCmdListTraits>::CmdListImpl", tError,
                             "Init graphics descriptor cache failed");
    tError = tCompute.Init(0xE);
    if (tError.nKind)
        sub_0000000140A15620(2, "pm_dx12::CmdListImpl<struct pm_dx12::ComputeCmdListTraits>::CmdListImpl", tError,
                             "Init compute descriptor cache failed");
}
