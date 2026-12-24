#include <new>
#include <emmintrin.h>
#include <stdint.h>

typedef void* (*AllocHook_140772820)(unsigned long long, unsigned long long, int);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

inline void* Alloc_140F38D80(unsigned long long nSize, unsigned long long nAlign, int nFlags)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, nFlags);
    return sub_0000000140771E50(nSize, nAlign, nFlags);
}

struct Range_FBCEB0{unsigned int* data;unsigned int count;};
static __declspec(noinline) bool sub_0000000140F38BE0(Range_FBCEB0* range);
// The verified check that every value of a range is the same, kept here so the compiler sees which registers it
// leaves alone, as the original's whole-program build did.
// 0x0000000140F38BE0
static bool sub_0000000140F38BE0(Range_FBCEB0* range){unsigned int* p=range->data;if(!p||!range->count)return true;unsigned int value=*p;uintptr_t end=(uintptr_t)p+(unsigned int)(range->count*4);__m128i expected=_mm_set1_epi32(value);uintptr_t limit=end-32;if(((unsigned char)(uintptr_t)p&15)==0){while((uintptr_t)p<=limit){__m128i a=_mm_castps_si128(_mm_load_ps((float*)p));__m128i b=_mm_castps_si128(_mm_load_ps((float*)(p+4)));a=_mm_cmpeq_epi32(a,expected);b=_mm_cmpeq_epi32(b,expected);if(_mm_movemask_ps(_mm_and_ps(_mm_castsi128_ps(b),_mm_castsi128_ps(a)))!=15)return false;p+=8;}}else{while((uintptr_t)p<=limit){__m128i a=_mm_castps_si128(_mm_loadu_ps((float*)p));__m128i b=_mm_castps_si128(_mm_loadu_ps((float*)(p+4)));a=_mm_cmpeq_epi32(a,expected);b=_mm_cmpeq_epi32(b,expected);if(_mm_movemask_ps(_mm_and_ps(_mm_castsi128_ps(b),_mm_castsi128_ps(a)))!=15)return false;p+=8;}}while((uintptr_t)p<end){if(*p!=value)return false;++p;}return true;}

extern const int g_000000014162B26C;   // 0x000000014162B26C
extern unsigned int g_0000000141D1E86C;   // 0x0000000141D1E86C

struct Table_140F38D80
{
    char pad00[8];
    void** ppEntries;                       // 0x08
    char pad10[0x0C];
    unsigned int nCurrent;                  // 0x1C
};
struct Device_140F38D80
{
    char pad000[0x290];
    Table_140F38D80* pTable;                // 0x290
};
struct Context_140F38D80
{
    char pad00[0x10];
    Device_140F38D80* pDevice;              // 0x10
};

struct Vec4_140F38D80 { float x, y, z, w; };
struct Rect_140F38D80
{
    int nLeft;                              // 0x00
    char pad04[0x0C];
    double fScale;                          // 0x10
    char pad18[8];
};

struct Pass_140F38D80;
// The pass's binding: its owner, device, current entry, the index range and the shared index of that range.
struct Binding_140F38D80
{
    Pass_140F38D80* pOwner;                 // 0x00
    Device_140F38D80* pDevice;              // 0x08
    void* pEntry;                           // 0x10
    Range_FBCEB0 tRange;                    // 0x18
    int nSharedIndex;                       // 0x28
};

struct Pass_140F38D80
{
    char pad00[0x20];
    void* pScratch;                         // 0x20
    unsigned int nScratchSize;              // 0x28
    char pad2C[4];
    struct Task
    {
        Pass_140F38D80* pSelf;              // 0x30
        Binding_140F38D80* pBinding;        // 0x38
        Context_140F38D80* pContext;        // 0x40
        void* pTarget;                      // 0x48
        bool bDone;                         // 0x50
        int nState;                         // 0x54

        Task(Pass_140F38D80* p, Binding_140F38D80* b, Context_140F38D80* c, void* t) { pTarget = t; pContext = c; pBinding = b; pSelf = p; bDone = false; nState = 0; }
    };
    Task tTask;                             // 0x30
    Binding_140F38D80 tBinding;             // 0x58
    char pad88[8];
    void* pSource;                          // 0x90
    Context_140F38D80* pContext2;           // 0x98
    void* pExtra;                           // 0xA0
    void* pTarget2;                         // 0xA8
    void* pB0;                              // 0xB0
    Vec4_140F38D80 tA;                      // 0xB8
    Vec4_140F38D80 tB;                      // 0xC8
    Vec4_140F38D80 tC;                      // 0xD8
    bool bFlag;                             // 0xE8
    char padE9[7];
    Rect_140F38D80 tRect;                   // 0xF0
    int nLeft;                              // 0x110
    float fScale;                           // 0x114
    int nKind;                              // 0x118
    char pad11C[8];
    int n124;                               // 0x124

    void Setup(void* pSource, Context_140F38D80* pContext, void* pExtra, Range_FBCEB0* pRange, void* pTarget, int nKind,
        const Vec4_140F38D80* pA, const Vec4_140F38D80* pB, const Vec4_140F38D80* pC, const Rect_140F38D80* pRect, bool bFlag);
};

// Sets the pass up for one draw: binds the device's current entry and the index range (with its shared index when all
// indices are the same), keeps the arguments, and makes the scratch buffer when there is none yet.
// 0x0000000140F38D80
void Pass_140F38D80::Setup(void* pNewSource, Context_140F38D80* pNewContext, void* pNewExtra, Range_FBCEB0* pRange,
    void* pNewTarget, int nNewKind, const Vec4_140F38D80* pA, const Vec4_140F38D80* pB, const Vec4_140F38D80* pC,
    const Rect_140F38D80* pRect, bool bNewFlag)
{
    Binding_140F38D80* pNewBinding = &tBinding;
    Device_140F38D80* pDevice = pNewContext->pDevice;
    pNewBinding->pOwner = this;
    pNewBinding->pDevice = pDevice;
    pNewBinding->tRange = *pRange;
    pNewBinding->nSharedIndex = g_000000014162B26C;
    if (pRange->data && pRange->count && sub_0000000140F38BE0(pRange))
        pNewBinding->nSharedIndex = *pRange->data;
    pNewBinding->pEntry = pDevice->pTable->ppEntries[pDevice->pTable->nCurrent];
    new (&tTask) Task(this, pNewBinding, pNewContext, pNewTarget);
    pTarget2 = pNewTarget;
    nKind = nNewKind;
    pSource = pNewSource;
    pContext2 = pNewContext;
    pExtra = pNewExtra;
    pB0 = nullptr;
    tA = *pA;
    tB = *pB;
    tC = *pC;
    tRect = *pRect;
    nLeft = pRect->nLeft;
    fScale = (float)pRect->fScale;
    bFlag = bNewFlag;
    n124 = 0;

    if (!pScratch && g_0000000141D1E86C)
    {
        unsigned int nSize = g_0000000141D1E86C;
        pScratch = Alloc_140F38D80(nSize, 0x40, 2);
        if (pScratch)
            nScratchSize = nSize;
    }
}
