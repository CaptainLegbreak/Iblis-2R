// 0x00000001406CEB50  font system shutdown: frees the 14 cached glyph sets, the face list, every loaded face, then FreeType
#include <cstring>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Handle_1406CEB50;
void sub_00000001405EA580(Handle_1406CEB50* pHandle);   // 0x00000001405EA580

struct GlyphSet_1406CEB50
{
    Handle_1406CEB50* pHandle;              // 0x00
    void* pMemory;                          // 0x08
    char pad10[0x18];
};
extern GlyphSet_1406CEB50 g_0000000141E29060[14];   // 0x0000000141E29060
// iblis: differs the 14 glyph sets are typed here to reach their fields; the at-exit destructor only needs their storage

struct Element_1415B91D0
{
    char aData[0x8];
};
struct Array_1415B91D0
{
    Element_1415B91D0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};
void sub_00000001406D60B0(void** pBegin, void** pEnd);   // 0x00000001406D60B0
extern Array_1415B91D0 g_0000000141A89200;   // 0x0000000141A89200

void sub_00000001406D3BA0();   // 0x00000001406D3BA0

struct FT_FaceRec_DF_FT;
int sub_00000001409D7960(FT_FaceRec_DF_FT* face);   // 0x00000001409D7960

struct FaceAllocator_1406CEB50;
struct FaceAllocatorVtbl_1406CEB50
{
    void* apSlots[4];
    void (*pfnFree)(FaceAllocator_1406CEB50* pThis, void* pMemory);   // 0x20
};
struct FaceAllocator_1406CEB50
{
    const FaceAllocatorVtbl_1406CEB50* pVtbl;
};
extern FaceAllocator_1406CEB50 g_0000000141A87EB8;   // 0x0000000141A87EB8
// iblis: differs the storage is the face allocator object; its initializer only writes its vtable

struct Face_1406CEB50
{
    int nId;                                // 0x00
    void* pMemory;                          // 0x08
    FT_FaceRec_DF_FT* pFace;                // 0x10
};
extern Face_1406CEB50 g_0000000141EF7040[11];   // 0x0000000141EF7040

struct Allocator_1409D8E00;
typedef void* (*AllocFn_1409D8E00)(Allocator_1409D8E00* pAllocator, unsigned long long nSize);
struct Allocator_1409D8E00
{
    void* pUnknown;                         // 0x00
    AllocFn_1409D8E00 pfnAlloc;             // 0x08
    void* pUnknown10;                       // 0x10
    void* pUnknown18;                       // 0x18
};
extern Allocator_1409D8E00 g_0000000141EF7148;   // 0x0000000141EF7148
struct State_1409D8E00;
extern State_1409D8E00* g_0000000141EF7038;   // 0x0000000141EF7038
int sub_00000001409D8E80();   // 0x00000001409D8E80

// 0x00000001406CEB50
void sub_00000001406CEB50()
{
    // non-original: the walk is written over the memory fields (the handle sits just before each), which is where the
    // original keeps its pointer
    void** ppMemory = &g_0000000141E29060[0].pMemory;
    for (unsigned long long n = 14; n; --n, ppMemory += 5)
    {
        Handle_1406CEB50*& pHandle = ((Handle_1406CEB50**)ppMemory)[-1];
        if (pHandle)
        {
            sub_00000001405EA580(pHandle);
            pHandle = nullptr;
        }
        void* pMemory = *ppMemory;
        *ppMemory = nullptr;
        if (pMemory)
            GetAllocator()->Free(pMemory);
    }
    sub_00000001406D60B0((void**)g_0000000141A89200.pData, (void**)(g_0000000141A89200.pData + g_0000000141A89200.nCount));
    g_0000000141A89200.nCount = 0;
    sub_00000001406D3BA0();
    for (int i = 0; i < 11; ++i)
    {
        Face_1406CEB50& tFace = g_0000000141EF7040[i];
        if (tFace.pFace)
        {
            sub_00000001409D7960(tFace.pFace);
            tFace.pFace = nullptr;
        }
        g_0000000141A87EB8.pVtbl->pfnFree(&g_0000000141A87EB8, tFace.pMemory);
        tFace.pMemory = nullptr;
        tFace.nId = 0;
    }
    if (g_0000000141EF7038)
    {
        sub_00000001409D8E80();
        g_0000000141EF7038 = nullptr;
        memset(&g_0000000141EF7148, 0, sizeof(g_0000000141EF7148));
    }
}
