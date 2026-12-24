// pm_dx12::CmdListImpl<pm_dx12::ComputeCmdListTraits>'s constructor: the descriptor streams, one descriptor binder each for
// graphics and compute, the bound resources and the pipeline state, then a null descriptor for each binder.
#include <new>

struct ErrorInfo_00000001409BE600
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04

    ErrorInfo_00000001409BE600() {}
    ErrorInfo_00000001409BE600(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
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

    Entry* sub_00000001409A4350(unsigned nIndex, unsigned nCount, const char* szName);   // 0x00000001409A4350
    void sub_00000001409AE280();            // 0x00000001409AE280
};

struct Array_A16C60
{
    unsigned long long* data;
    unsigned long long size;
    unsigned long long capacity : 63;
    unsigned long long notOwned : 1;

    Array_A16C60() : data(nullptr), size(0), capacity(0), notOwned(0) {}
};
void sub_00000001409A4050(Array_A16C60* self, unsigned long long required);   // 0x00000001409A4050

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
        sub_00000001409A4050(&tHandles, 0x400);
    }
    ErrorInfo_00000001409BE600 Init(unsigned nIndex)
    {
        Arena* p = pArena;
        Entry* pEntry = p->sub_00000001409A4350(nIndex, 1, "Transient CBV descriptors");
        if (!pEntry)
        {
            p->sub_00000001409AE280();
            pEntry = p->sub_00000001409A4350(nIndex, 1, "Transient CBV descriptors");
            if (!pEntry)
                return ErrorInfo_00000001409BE600(2, 0, 0);
        }
        tNull.data = p->first + p->stride * pEntry->index;
        tNull.entry = pEntry;
        return ErrorInfo_00000001409BE600(0, 0, 0);
    }
};

struct D2Pair1408E3440Strc
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};
struct D2Object1408E3440Strc
{
    void* p0;                               // 0x00
    unsigned char b8;                       // 0x08
    char pad0x09[0x10 - 0x09];
    short n10;                              // 0x10
    void* p18;                              // 0x18
    D2Pair1408E3440Strc tPair;              // 0x20

    D2Object1408E3440Strc();                // 0x00000001408E3440
};

extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_0000000141678E40[];   // 0x0000000141678E40
extern const char g_0000000141678E38[];   // 0x0000000141678E38

struct Device_1409C5520
{
    char pad00[0x10];
    void* pAllocator;                       // 0x10
    void* pUnk18;                           // 0x18
};
struct Owner_1409C5520
{
    void* pUnk00;
    Device_1409C5520* pDevice;              // 0x08
    char pad10[0x4C0];
    char tHeap[0x308];                      // 0x4D0
    char tSamplers[0x100];                  // 0x7D8
    char tDescriptors[0x100];               // 0x8D8
    char tViews[0x100];                     // 0x9D8
};

struct Child_1409C5520
{
    const void* pVtbl;                      // 0x00
    Device_1409C5520* pDevice;              // 0x08
    void* pAllocator;                       // 0x10
    void* pUnk18;                           // 0x18

    Child_1409C5520(Device_1409C5520* p) : pVtbl(g_0000000141645A60), pDevice(p), pAllocator(p->pAllocator), pUnk18(p->pUnk18) {}
    ErrorInfo_00000001409BE600 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BE600 tInfo, const char* szWhat);   // 0x00000001409A2A10
};

struct Commands_1409C5520
{
    const void* pVtbl;                      // 0x00
    Owner_1409C5520* pOwner;                // 0x08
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

    Commands_1409C5520(Owner_1409C5520* p)
        : pVtbl(g_0000000141678E40), pOwner(p), p10(nullptr), p18(nullptr), p20(nullptr), p28(nullptr), b30(false), p38(nullptr),
          p48(nullptr), p50(nullptr), p58(nullptr), p60(nullptr), p68(nullptr), p70(nullptr)
    {
    }
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Tail_1409C5520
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

    Tail_1409C5520() : p0(nullptr), b8(15), n10(0), p18(nullptr), n20(0), n28(0), p30(nullptr), b38(false), n40(0), b42(false) {}
};
struct Pool_1409C5520
{
    int nCount;                             // 0x000
    char aItems[8][0x30];                   // 0x008
    __forceinline D2Object1408E3440Strc* At(int i) { return (D2Object1408E3440Strc*)aItems[i]; }
    Tail_1409C5520 tTail;                   // 0x188

    Pool_1409C5520() : nCount(0) { D2Object1408E3440Strc* p = (D2Object1408E3440Strc*)aItems; for (unsigned long long n = 8; n; --n) { D2Object1408E3440Strc* q = p++; new (q) D2Object1408E3440Strc(); } }
};

struct DeviceChild_1409C5520 : Child_1409C5520
{
    DeviceChild_1409C5520(Device_1409C5520* p) : Child_1409C5520(p) { pVtbl = g_0000000141678E38; }
};

struct CmdListImpl_1409C5520 : DeviceChild_1409C5520
{
    Commands_1409C5520 tCommands;           // 0x20
    DescriptorStream tSamplers;             // 0x98
    DescriptorStream tViews;                // 0xB8
    DescriptorBinder tGraphics;             // 0xD8
    DescriptorBinder tCompute;              // 0x150
    Pool_1409C5520 tPool;                   // 0x1C8

    CmdListImpl_1409C5520(Owner_1409C5520* pOwner);
};

// 0x00000001409C5520
CmdListImpl_1409C5520::CmdListImpl_1409C5520(Owner_1409C5520* pOwner)
    : DeviceChild_1409C5520(pOwner->pDevice), tCommands(pOwner),
      tSamplers((Arena*)&pOwner->tHeap, (Arena*)&pOwner->tSamplers), tViews((Arena*)&pOwner->tHeap, (Arena*)&pOwner->tViews),
      tGraphics((Arena*)&pOwner->tDescriptors, &tSamplers, &tViews), tCompute((Arena*)&pOwner->tDescriptors, &tSamplers, &tViews)
{
    ErrorInfo_00000001409BE600 tError = tGraphics.Init(0x62);
    if (tError.nKind)
        sub_00000001409A2A10(2, "pm_dx12::CmdListImpl<struct pm_dx12::ComputeCmdListTraits>::CmdListImpl", tError,
                             "Init graphics descriptor cache failed");
    tError = tCompute.Init(0xE);
    if (tError.nKind)
        sub_00000001409A2A10(2, "pm_dx12::CmdListImpl<struct pm_dx12::ComputeCmdListTraits>::CmdListImpl", tError,
                             "Init compute descriptor cache failed");
}
