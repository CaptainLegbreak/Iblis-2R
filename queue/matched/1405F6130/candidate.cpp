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
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
};

struct String_140C2E2D0
{
    const char* pData;        // 0x00
    unsigned long long nSize; // 0x08
    long long nCapacity;      // 0x10
};

struct Node_140C2E2D0
{
    char _unk00[0x30];
    void* pValue; // 0x30
};

unsigned long long sub_000000014005F960(const void* pData, unsigned long long nSize);   // 0x000000014005F960
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey); // 0x0000000140064A60

extern unsigned long long g_00000001419995B8; // 0x00000001419995B8
struct Node_1405F5EB0;
extern Node_1405F5EB0** g_00000001419995C0;   // 0x00000001419995C0

// A string with 128 bytes of storage of its own; the top bit of its capacity is set while it uses them.
struct Text128_1405F6130
{
    char* pData;                       // 0x00
    unsigned long long nSize;          // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[128]; // 0x18

    // Inlined from 0x0000000140488250.
    Text128_1405F6130(const char* pText)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = '\0';
        const unsigned long long nLength = *pText ? strlen(pText) : 0;
        nCapacity = 0x7F;
        bNotOwned = 1;
        (reinterpret_cast<String_1400357E0*>(this))->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = '\0';
        nSize = nLength;
    }
};

// Looks a name up in the global name table and returns what it maps to, or null.
// 0x00000001405F6130
void* sub_00000001405F6130(const char* szName)
{
    Text128_1405F6130 tName(szName);
    void* pResult = 0;
    Node_140C2E2D0** ppBuckets = (*(Node_140C2E2D0***)&g_00000001419995C0);
    char* pData = Get_L(tName.pData);
    if (ppBuckets)
    {
        unsigned long long nHash = sub_000000014005F960((const void*)pData, tName.nSize);
        nHash &= g_00000001419995B8 - 1;
        Node_140C2E2D0* pNode = *sub_0000000140064A60(nHash, &ppBuckets[nHash], reinterpret_cast<const String_140C2E2D0*>(&tName));
        if (pNode)
            pResult = pNode->pValue;
    }
    if (!tName.bNotOwned)
        sub_0000000140B3AC60()->Free(pData);
    return pResult;
}
