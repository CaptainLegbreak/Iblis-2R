// 0x000000014065EFB0  font system shutdown: frees the 14 cached glyph sets, the face list, every loaded face, then FreeType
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Handle_14065EFB0;
void AddItemUnlessNull(void* pItem);   // 0x000000014057B9E0

struct GlyphSet_14065EFB0
{
    Handle_14065EFB0* pHandle;              // 0x00
    void* pMemory;                          // 0x08
    char pad10[0x18];
};
extern GlyphSet_14065EFB0 g_0000000141D39DE0[14];   // 0x0000000141D39DE0

struct Element_14152AA60
{
    char aData[0x8];
};
struct Array_14152AA60
{
    Element_14152AA60* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};
void sub_0000000140666480(void** pBegin, void** pEnd);   // 0x0000000140666480
extern Array_14152AA60 g_000000014199A000;   // 0x000000014199A000

void sub_0000000140663F70();   // 0x0000000140663F70

struct FT_FaceRec_DF_FT;
int sub_0000000140964D50(FT_FaceRec_DF_FT* face);   // 0x0000000140964D50

struct FaceAllocator_14065EFB0;
struct FaceAllocatorVtbl_14065EFB0
{
    void* apSlots[4];
    void (*pfnFree)(FaceAllocator_14065EFB0* pThis, void* pMemory);   // 0x20
};
struct FaceAllocator_14065EFB0
{
    const FaceAllocatorVtbl_14065EFB0* pVtbl;
};
extern FaceAllocator_14065EFB0 g_0000000141998CB8;   // 0x0000000141998CB8

struct Face_14065EFB0
{
    int nId;                                // 0x00
    void* pMemory;                          // 0x08
    FT_FaceRec_DF_FT* pFace;                // 0x10
};
extern Face_14065EFB0 g_0000000141E07DD0[11];   // 0x0000000141E07DD0

struct Allocator_1409661F0;
typedef void* (*AllocFn_1409661F0)(Allocator_1409661F0* pAllocator, unsigned long long nSize);
struct Allocator_1409661F0
{
    void* pUnknown;                         // 0x00
    AllocFn_1409661F0 pfnAlloc;             // 0x08
    void* pUnknown10;                       // 0x10
    void* pUnknown18;                       // 0x18
};
extern Allocator_1409661F0 g_0000000141E07EE0;   // 0x0000000141E07EE0
struct State_1409661F0;
extern State_1409661F0* g_0000000141E07ED8;   // 0x0000000141E07ED8
int sub_0000000140966270();   // 0x0000000140966270

// 0x000000014065EFB0
void sub_000000014065EFB0()
{
    // non-original: the walk is written over the memory fields (the handle sits just before each), which is where the
    // original keeps its pointer
    void** ppMemory = &g_0000000141D39DE0[0].pMemory;
    for (unsigned long long n = 14; n; --n, ppMemory += 5)
    {
        Handle_14065EFB0*& pHandle = ((Handle_14065EFB0**)ppMemory)[-1];
        if (pHandle)
        {
            AddItemUnlessNull((void*)pHandle);
            pHandle = nullptr;
        }
        void* pMemory = *ppMemory;
        *ppMemory = nullptr;
        if (pMemory)
            GetAllocator()->Free(pMemory);
    }
    sub_0000000140666480((void**)g_000000014199A000.pData, (void**)(g_000000014199A000.pData + g_000000014199A000.nCount));
    g_000000014199A000.nCount = 0;
    sub_0000000140663F70();
    for (int i = 0; i < 11; ++i)
    {
        Face_14065EFB0& tFace = g_0000000141E07DD0[i];
        if (tFace.pFace)
        {
            sub_0000000140964D50(tFace.pFace);
            tFace.pFace = nullptr;
        }
        g_0000000141998CB8.pVtbl->pfnFree(&g_0000000141998CB8, tFace.pMemory);
        tFace.pMemory = nullptr;
        tFace.nId = 0;
    }
    if (g_0000000141E07ED8)
    {
        sub_0000000140966270();
        g_0000000141E07ED8 = nullptr;
        memset(&g_0000000141E07EE0, 0, sizeof(g_0000000141E07EE0));
    }
}
