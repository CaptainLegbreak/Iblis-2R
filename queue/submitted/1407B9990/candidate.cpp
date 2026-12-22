#include <xmmintrin.h>
#include <intrin.h>
// non-original: a store or load written as an intrinsic, which the compiler moves less freely than a plain one
template<unsigned long long N> struct Raw_L;
template<> struct Raw_L<1> { typedef char T; static __forceinline void Put(volatile void* p, char v) { __iso_volatile_store8((volatile char*)p, v); } static __forceinline char Get(const volatile void* p) { return __iso_volatile_load8((const volatile char*)p); } };
template<> struct Raw_L<2> { typedef short T; static __forceinline void Put(volatile void* p, short v) { __iso_volatile_store16((volatile short*)p, v); } static __forceinline short Get(const volatile void* p) { return __iso_volatile_load16((const volatile short*)p); } };
template<> struct Raw_L<4> { typedef int T; static __forceinline void Put(volatile void* p, int v) { __iso_volatile_store32((volatile int*)p, v); } static __forceinline int Get(const volatile void* p) { return __iso_volatile_load32((const volatile int*)p); } };
template<> struct Raw_L<8> { typedef __int64 T; static __forceinline void Put(volatile void* p, __int64 v) { __iso_volatile_store64((volatile __int64*)p, v); } static __forceinline __int64 Get(const volatile void* p) { return __iso_volatile_load64((const volatile __int64*)p); } };
template<class D, class V> __forceinline void Put_L(D& d, V v) { D t = (D)v; Raw_L<sizeof(D)>::Put(&d, *(typename Raw_L<sizeof(D)>::T*)&t); }
template<class V> __forceinline void Put_L(float& d, V v) { _mm_store_ss(&d, _mm_set_ss((float)v)); }
template<class D> __forceinline D Get_L(const D& d) { typename Raw_L<sizeof(D)>::T t = Raw_L<sizeof(D)>::Get(&d); return *(D*)&t; }
__forceinline float Get_L(const float& d) { return _mm_cvtss_f32(_mm_load_ss(&d)); }
// Returns a shared object, building it on first use: two hash tables, a lock, a block pool of 0x28-byte blocks
// and a few limits; torn down at exit by 0x00000001415B9960.

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" int __cdecl atexit(void(__cdecl* pfn)(void));

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);

struct IAllocator_415AEB00;

struct sub_000000014002D290_ListNode
{
    sub_000000014002D290_ListNode* pNext; // 0x00
    sub_000000014002D290_ListNode* pPrev; // 0x08
};

struct sub_0000000140BC7BB0_Object
{
    IAllocator_415AEB00* pAllocator;     // 0x00
    int nBlockSize;                      // 0x08
    int nChunkSize;                      // 0x0C
    int nAlign;                          // 0x10
    sub_000000014002D290_ListNode tFree; // 0x18
    sub_000000014002D290_ListNode tUsed; // 0x28
    void* aSlots[8];                     // 0x38
    void* pMemory;                       // 0x78
    int nUnknown80;                      // 0x80
    int nCount;                          // 0x84
    long long nUnknown88;                // 0x88
    int nUnknown90;                      // 0x90
    int nState;                          // 0x94
    _RTL_SRWLOCK tLock;                  // 0x98
};

struct sub_00000001407BBDA0_Object;

struct HashTable_1407B9990
{
    long long nBucketCount; // 0x00
    void* pFirst;           // 0x08
    void* pSecond;          // 0x10
    float fMaxLoad;         // 0x18
};

struct Registry_1407B9990
{
    unsigned char aHeader[0x28];         // 0x00
    HashTable_1407B9990 tNames;          // 0x28
    unsigned char tSection[0x28];        // 0x48 (CRITICAL_SECTION)
    const void* pVtbl;                   // 0x70
    void* p78;                           // 0x78
    HashTable_1407B9990 tEntries;        // 0x80
    sub_000000014002D290_ListNode tList; // 0xA0
    long long nRangeMin;                 // 0xB0
    long long nRangeMax;                 // 0xB8
    long long nLimit;                    // 0xC0
    sub_0000000140BC7BB0_Object tPool;   // 0xC8
    void* pBlocks;                       // 0x168
    long long nBudget;                   // 0x170
    long long nSizeA;                    // 0x178
    long long nSizeB;                    // 0x180
    long long nBatch;                    // 0x188
};

IAllocator_415AEB00* sub_0000000140BB4BD0();                                              // 0x0000000140BB4BD0
void sub_00000001407BBDA0(sub_00000001407BBDA0_Object* pObject, unsigned __int64 nValue); // 0x00000001407BBDA0
void sub_00000001415B9960();                                                              // 0x00000001415B9960
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

extern const unsigned char g_000000014173CBF8[]; // 0x000000014173CBF8
extern Registry_1407B9990 g_0000000142067B08;    // 0x0000000142067B08
// iblis: differs the object itself; the destructor unit only needs its address

struct Initializer_00000001407B9990
{
    Initializer_00000001407B9990()
    {
        Registry_1407B9990& tRegistry = g_0000000142067B08;
        tRegistry.tNames.nBucketCount = 8;
        tRegistry.tNames.pSecond = 0;
        tRegistry.tNames.pFirst = 0;
        tRegistry.tNames.fMaxLoad = 1.0f;
        tRegistry.pVtbl = g_000000014173CBF8;
        tRegistry.tEntries.nBucketCount = 8;
        tRegistry.tEntries.pSecond = 0;
        tRegistry.tEntries.pFirst = 0;
        tRegistry.tEntries.fMaxLoad = 1.0f;
        tRegistry.tList.pNext = &tRegistry.tList;
        tRegistry.tList.pPrev = &tRegistry.tList;
        tRegistry.nRangeMin = 0;
        tRegistry.nRangeMax = 0x40;
        tRegistry.nLimit = 10;
        sub_00000001407BBDA0((sub_00000001407BBDA0_Object*)&tRegistry.tEntries, 0x4A);
        InitializeCriticalSection(tRegistry.tSection);

        sub_0000000140BC7BB0_Object& tPool = tRegistry.tPool;
        tPool.pAllocator = sub_0000000140BB4BD0();
        tPool.nBlockSize = 0x28;
        tPool.nChunkSize = 0x200;
        tPool.nAlign = 8;
        tPool.tFree.pNext = &tPool.tFree;
        tPool.tFree.pPrev = &tPool.tFree;
        tPool.tUsed.pNext = &tPool.tUsed;
        tPool.tUsed.pPrev = &tPool.tUsed;
        memset(tPool.aSlots, 0, sizeof(tPool.aSlots));
        tPool.pMemory = 0;
        tPool.nUnknown80 = 0;
        tPool.nCount = 0;
        tPool.nUnknown88 = 0;
        tPool.nUnknown90 = 0;
        tPool.nState = 1;
        InitializeSRWLock(&tPool.tLock);

        tRegistry.nSizeA = 0x20000000;
        tRegistry.nSizeB = 0x600;
        Put_L(tRegistry.pBlocks, 0);
        tRegistry.nBudget = 0x4000;
        tRegistry.nBatch = 0x800;
        atexit(sub_00000001415B9960);
    }
};

// 0x00000001407B9990
Registry_1407B9990* sub_00000001407B9990()
{
    static Initializer_00000001407B9990 s_tInit;
    return &g_0000000142067B08;
}
