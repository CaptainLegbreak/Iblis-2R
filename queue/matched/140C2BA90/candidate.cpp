#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include "D2R/Allocator.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct IDevice_140C2AD70;
struct Owner_140C2AD70
{
    void Shutdown();   // 0x0000000140C2AD70
};

struct Rest_140C2BA90
{
    int n00, n04, n08, n0C, n10;
};
struct Buffers_140C2BA90
{
    void* pFirst;                           // 0x00
    unsigned long long nFirst;              // 0x08
    void* pSecond;                          // 0x10
    int nSecond;                            // 0x18
    Rest_140C2BA90 tRest;                   // 0x1C

    Buffers_140C2BA90() : pFirst(nullptr), nFirst(0), pSecond(nullptr), nSecond(0), tRest() {}
};

extern const char g_000000014164C458[];   // 0x000000014164C458

#include <cstring>
struct All_140C2BA90
{
    unsigned long long nReserved;
    unsigned long long nFirst;
    void* pSecond;
    int nSecond;
    int nPad;
    void* p0;
    void* p8;

    All_140C2BA90() : nReserved(0), nFirst(0) { memset(&nPad, 0, 20); pSecond = nullptr; nSecond = 0; }
};
// Reads the movie file: its device, two buffers and the file's handle.
struct Reader_140C2B290
{
    const void* pVtbl;                      // 0x00
    IDevice_140C2AD70* pDevice;             // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    All_140C2BA90 tAll;

    Reader_140C2B290() : pVtbl(g_000000014164C458), n10(0), n14(0), tAll() { pDevice = nullptr; }
    ~Reader_140C2B290()
    {
        pVtbl = g_000000014164C458;
        reinterpret_cast<Owner_140C2AD70*>(this)->Shutdown();
    }
    Reader_140C2B290& operator=(Reader_140C2B290&& tOther)
    {
        pDevice = tOther.pDevice;
        n10 = tOther.n10;
        tAll = tOther.tAll;
        return *this;
    }
};

struct Owned_140769030;
void sub_0000000140769030(Owned_140769030* pOwned);   // 0x0000000140769030
struct Segment_14076AE50
{
    char unk0x00[8];
    ~Segment_14076AE50() { sub_0000000140769030(reinterpret_cast<Owned_140769030*>(this)); }
};

struct Range_140C2BA90
{
    unsigned long long nFirst;
    unsigned long long nLast;
};
struct alignas(16) State_140C2BA90
{
    Range_140C2BA90 tDone;                  // 0x00
    Range_140C2BA90 tLoop;                  // 0x10
    bool b20;                               // 0x20
    bool b21;                               // 0x21
    bool b22;                               // 0x22
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30
    int n38;                                // 0x38
};

struct Array_140208280
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  the top bit marks storage it does not own

    void Free()
    {
        if (nCapacity >= 0)
        {
            unsigned int* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
void sub_0000000140208280(Array_140208280* pThis, Array_140208280* pOther);   // 0x0000000140208280

struct Owner_14088FB00
{
    void Add(void* pItem);   // 0x000000014088FB00
};
struct Pointer_140C2BA90
{
    void* p;
};
struct Texture_140C2BA90
{
    Pointer_140C2BA90 tTexture;             // 0x00
    Array_140208280 tPixels;                // 0x08
    int nWidth;                             // 0x20
    int nHeight;                            // 0x24
    int nFormat;                            // 0x28
    int n2C;                                // 0x2C

    Texture_140C2BA90() { memset(&nWidth, 0, 16); tPixels.pData = nullptr; memset(&tTexture, 0, 8); tPixels.nSize = 0; tPixels.nCapacity = 0; }
};

struct RefCount_140C2BA90
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct Shared_140C2BA90
{
    void* pObject;                          // 0x00
    RefCount_140C2BA90* pCount;             // 0x08

    void reset()
    {
        RefCount_140C2BA90* pOld = pCount;
        *reinterpret_cast<unsigned long long*>(&pObject) = 0;
        *reinterpret_cast<unsigned long long*>(&pCount) = 0;
        if (pOld)
            pOld->Release();
    }
};

extern Reader_140C2B290 g_00000001419560D0;   // 0x00000001419560D0
extern Segment_14076AE50* g_0000000141956118;   // 0x0000000141956118
extern State_140C2BA90 g_0000000141956120;   // 0x0000000141956120
extern Texture_140C2BA90 g_0000000141956160;   // 0x0000000141956160
extern Shared_140C2BA90 g_0000000141956190;   // 0x0000000141956190
// iblis: differs the first word of the shared pointer this function resets: 0x0000000140C2B860 only reads the object through it
extern Shared_140C2BA90 g_00000001419561A0;   // 0x00000001419561A0
extern char g_0000000141C1C7A8[];   // 0x0000000141C1C7A8

inline void ResetState(State_140C2BA90& tState)
{
    *reinterpret_cast<__m128i*>(&tState.tDone) = _mm_setzero_si128();
    *reinterpret_cast<__m128i*>(&tState.tLoop) = _mm_set_epi64x(-1, 0);
    tState.b20 = false;
    tState.b21 = false;
    tState.b22 = false;
    tState.n28 = 0;
    tState.n30 = 0;
    tState.n38 = 0;
}

inline void ResetTexture(Texture_140C2BA90& tTexture)
{
    Texture_140C2BA90 tNew;
    tTexture.tTexture = tNew.tTexture;
    if (tTexture.tPixels.nCapacity >= 0)
    {
        unsigned int* pOld = tTexture.tPixels.pData;
        sub_0000000140B3AC60()->Free(pOld);
        tTexture.tPixels.pData = nullptr;
    }
    sub_0000000140208280(&tTexture.tPixels, &tNew.tPixels);
    tTexture.nWidth = tNew.nWidth;
    tTexture.nHeight = tNew.nHeight;
    tTexture.nFormat = tNew.nFormat;
    if (tNew.tPixels.nCapacity >= 0)
        sub_0000000140B3AC60()->Free(tNew.tPixels.pData);
}

// Closes the movie: the reader, the file's segment, the playback state, the texture and both tracks.
// 0x0000000140C2BA90
void sub_0000000140C2BA90()
{
    reinterpret_cast<Owner_140C2AD70*>(&g_00000001419560D0)->Shutdown();
    g_00000001419560D0 = Reader_140C2B290();
    Segment_14076AE50* pSegment = g_0000000141956118;
    g_0000000141956118 = nullptr;
    delete pSegment;
    ResetState(g_0000000141956120);
    if (g_0000000141956160.tTexture.p)
        reinterpret_cast<Owner_14088FB00*>(g_0000000141C1C7A8)->Add(g_0000000141956160.tTexture.p);
    ResetTexture(g_0000000141956160);
    g_0000000141956190.reset();
    g_00000001419561A0.reset();
}
