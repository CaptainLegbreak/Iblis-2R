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
struct Allocator_140CCA950
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141796C30[];                                 // 0x0000000141796C30
struct Object_14066E350
{
    Object_14066E350(void* pFirst, void* pSecond); // 0x000000014066E350
    // iblis: differs the caller passes two arguments that the constructor does not read
};

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140CCA950
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
    char aInline[16];             // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }

    void InitDataFirst()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

#pragma pack(push, 4)
struct Object_140CCA950
{
    const void* pVtbl;
    char unk0x008[0x168 - 0x8];
    String_140CCA950 t168; // 0x168
    String_140CCA950 t190; // 0x190
    String_140CCA950 t1B8; // 0x1B8
    int n1E0;              // 0x1E0
    int n1E4;              // 0x1E4
    void* p1E8;            // 0x1E8
    void* p1F0;            // 0x1F0
    void* p1F8;            // 0x1F8
};
#pragma pack(pop)

inline Object_140CCA950* Construct_140CCA950(Object_140CCA950* pThis, void* pFirst, void* pSecond)
{
    reinterpret_cast<Object_14066E350*>(pThis)->Object_14066E350::Object_14066E350(pFirst, pSecond);
    Put_L(pThis->pVtbl, g_0000000141796C30);
    pThis->t168.Init();
    pThis->t190.InitDataFirst();
    pThis->t1B8.InitDataFirst();
    pThis->n1E0 = 130;
    pThis->n1E4 = 1;
    pThis->p1E8 = 0;
    pThis->p1F0 = 0;
    pThis->p1F8 = 0;
    return pThis;
}

// Allocates the 0x200-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140CCA950
Object_140CCA950* sub_0000000140CCA950(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CCA950*>((char*)&g_0000000141A87F18)->Alloc(0x200, 4);
    return pMemory ? Construct_140CCA950((Object_140CCA950*)pMemory, pFirst, pSecond) : 0;
}
