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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IDevice_140CA6880;
struct Owner_140CA6880
{
    void Shutdown();   // 0x0000000140CA6880
};

struct Rest_140CA75A0
{
    int n00, n04, n08, n0C, n10;
};
struct Buffers_140CA75A0
{
    void* pFirst;                           // 0x00
    unsigned long long nFirst;              // 0x08
    void* pSecond;                          // 0x10
    int nSecond;                            // 0x18
    Rest_140CA75A0 tRest;                   // 0x1C

    Buffers_140CA75A0() : pFirst(nullptr), nFirst(0), pSecond(nullptr), nSecond(0), tRest() {}
};

extern const char g_0000000141739030[];   // 0x0000000141739030

#include <cstring>
struct All_140CA75A0
{
    unsigned long long nReserved;
    unsigned long long nFirst;
    void* pSecond;
    int nSecond;
    int nPad;
    void* p0;
    void* p8;

    All_140CA75A0() : nReserved(0), nFirst(0) { memset(&nPad, 0, 20); pSecond = nullptr; nSecond = 0; }
};
// Reads the movie file: its device, two buffers and the file's handle.
struct Reader_140CA6DA0
{
    const void* pVtbl;                      // 0x00
    IDevice_140CA6880* pDevice;             // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    All_140CA75A0 tAll;

    Reader_140CA6DA0() : pVtbl(g_0000000141739030), n10(0), n14(0), tAll() { pDevice = nullptr; }
    ~Reader_140CA6DA0()
    {
        pVtbl = g_0000000141739030;
        reinterpret_cast<Owner_140CA6880*>(this)->Shutdown();
    }
    Reader_140CA6DA0& operator=(Reader_140CA6DA0&& tOther)
    {
        pDevice = tOther.pDevice;
        n10 = tOther.n10;
        tAll = tOther.tAll;
        return *this;
    }
};

struct Owned_1407DA150;
void sub_00000001407DA150(Owned_1407DA150* pOwned);   // 0x00000001407DA150
struct Segment_1407DBF70
{
    char unk0x00[8];
    ~Segment_1407DBF70() { sub_00000001407DA150(reinterpret_cast<Owned_1407DA150*>(this)); }
};

struct Range_140CA75A0
{
    unsigned long long nFirst;
    unsigned long long nLast;
};
struct alignas(16) State_140CA75A0
{
    Range_140CA75A0 tDone;                  // 0x00
    Range_140CA75A0 tLoop;                  // 0x10
    bool b20;                               // 0x20
    bool b21;                               // 0x21
    bool b22;                               // 0x22
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30
    int n38;                                // 0x38
};

struct Array_14024D5D0
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  the top bit marks storage it does not own

    void Free()
    {
        if (nCapacity >= 0)
        {
            unsigned int* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
void sub_000000014024D5D0(Array_14024D5D0* pThis, Array_14024D5D0* pOther);   // 0x000000014024D5D0

struct Owner_1409010A0
{
    void Add(void* pItem);   // 0x00000001409010A0
};
struct Pointer_140CA75A0
{
    void* p;
};
struct Texture_140CA75A0
{
    Pointer_140CA75A0 tTexture;             // 0x00
    Array_14024D5D0 tPixels;                // 0x08
    int nWidth;                             // 0x20
    int nHeight;                            // 0x24
    int nFormat;                            // 0x28
    int n2C;                                // 0x2C

    Texture_140CA75A0() { memset(&nWidth, 0, 16); tPixels.pData = nullptr; memset(&tTexture, 0, 8); tPixels.nSize = 0; tPixels.nCapacity = 0; }
};

struct RefCount_140CA75A0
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
struct Shared_140CA75A0
{
    void* pObject;                          // 0x00
    RefCount_140CA75A0* pCount;             // 0x08

    void reset()
    {
        RefCount_140CA75A0* pOld = pCount;
        *reinterpret_cast<unsigned long long*>(&pObject) = 0;
        *reinterpret_cast<unsigned long long*>(&pCount) = 0;
        if (pOld)
            pOld->Release();
    }
};

extern Reader_140CA6DA0 g_0000000141A452C0;   // 0x0000000141A452C0
extern Segment_1407DBF70* g_0000000141A45308;   // 0x0000000141A45308
extern State_140CA75A0 g_0000000141A45310;   // 0x0000000141A45310
extern Texture_140CA75A0 g_0000000141A45350;   // 0x0000000141A45350
extern Shared_140CA75A0 g_0000000141A45380;   // 0x0000000141A45380
// iblis: differs the first word of the shared pointer this function resets: 0x0000000140CA7370 only reads the object through it
extern Shared_140CA75A0 g_0000000141A45390;   // 0x0000000141A45390
extern char g_0000000141D0B978[];   // 0x0000000141D0B978

inline void ResetState(State_140CA75A0& tState)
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

inline void ResetTexture(Texture_140CA75A0& tTexture)
{
    Texture_140CA75A0 tNew;
    tTexture.tTexture = tNew.tTexture;
    if (tTexture.tPixels.nCapacity >= 0)
    {
        unsigned int* pOld = tTexture.tPixels.pData;
        sub_0000000140BB4BD0()->Free(pOld);
        tTexture.tPixels.pData = nullptr;
    }
    sub_000000014024D5D0(&tTexture.tPixels, &tNew.tPixels);
    tTexture.nWidth = tNew.nWidth;
    tTexture.nHeight = tNew.nHeight;
    tTexture.nFormat = tNew.nFormat;
    if (tNew.tPixels.nCapacity >= 0)
        sub_0000000140BB4BD0()->Free(tNew.tPixels.pData);
}

// Closes the movie: the reader, the file's segment, the playback state, the texture and both tracks.
// 0x0000000140CA75A0
void sub_0000000140CA75A0()
{
    reinterpret_cast<Owner_140CA6880*>(&g_0000000141A452C0)->Shutdown();
    g_0000000141A452C0 = Reader_140CA6DA0();
    Segment_1407DBF70* pSegment = g_0000000141A45308;
    g_0000000141A45308 = nullptr;
    delete pSegment;
    ResetState(g_0000000141A45310);
    if (g_0000000141A45350.tTexture.p)
        reinterpret_cast<Owner_1409010A0*>(g_0000000141D0B978)->Add(g_0000000141A45350.tTexture.p);
    ResetTexture(g_0000000141A45350);
    g_0000000141A45380.reset();
    g_0000000141A45390.reset();
}
