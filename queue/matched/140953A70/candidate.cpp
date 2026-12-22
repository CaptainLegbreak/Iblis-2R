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
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct SharedBuffer_140953FE0
{
    long volatile nRefs; // 0x00
};

struct Bytes16_140953A70
{
    char a[16];
};

struct Entry_140953FE0
{
    SharedBuffer_140953FE0* pBuffer; // 0x00
    int n08;                         // 0x08
    Bytes16_140953A70 t0C;           // 0x0C
    char pad1C[0x4];
};

struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual int Virtual01(void* pArg, int nValue);
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Free(void* pMemory);
};

struct Array_140953A70
{
    Entry_140953FE0* pData; // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
};

struct StringRep_14057B2E0;
extern StringRep_14057B2E0 g_0000000141D2C200;   // 0x0000000141D2C200
extern D2Interface14092C060Strc* g_0000000141F25B80;                       // 0x0000000141F25B80
void sub_0000000140953FE0(Entry_140953FE0* pBegin, Entry_140953FE0* pEnd); // 0x0000000140953FE0

// Moves the entries into pDest (each source keeps the shared empty buffer), destroys the
// old range and frees the storage when the array owns it.
// 0x0000000140953A70
void sub_0000000140953A70(Array_140953A70* pArray, Entry_140953FE0* pDest)
{
    Entry_140953FE0* pEnd = pArray->pData + pArray->nSize;
    Entry_140953FE0* pOut = pDest;
    for (Entry_140953FE0* p = pArray->pData; p != pEnd; ++p)
    {
        pOut->pBuffer = p->pBuffer;
        _InterlockedIncrement(&(*(SharedBuffer_140953FE0*)&g_0000000141D2C200).nRefs);
        Put_L(p->pBuffer, &(*(SharedBuffer_140953FE0*)&g_0000000141D2C200));
        pOut->n08 = p->n08;
        pOut->t0C = p->t0C;
        ++pOut;
    }
    sub_0000000140953FE0(pArray->pData, pArray->pData + pArray->nSize);
    if (pArray->nCapacity >= 0)
    {
        g_0000000141F25B80->Free(pArray->pData);
        pArray->pData = 0;
    }
}
