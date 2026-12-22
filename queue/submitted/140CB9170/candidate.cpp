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
typedef unsigned char uint8_t;

struct Record_14009A8A0
{
    char pad0[0x30];
    short wUnk30; // 0x30
};

struct Controller_140CB9170
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
};

struct RecipeItem_140CB9170
{
    char pad0[0x34];
    unsigned char nKey; // 0x34
    char pad1[0x1e8 - 0x35];
};

struct Object_140CB9170
{
    char pad0[0x1a8];
    Controller_140CB9170* pController; // 0x1a8
    char pad1b0[0x58];
    RecipeItem_140CB9170* pItems; // 0x208
    unsigned long long nItems;    // 0x210
    void Method140CB9170(void* pUnused, int nId);
};

extern unsigned char g_0000000141D67CD0;                                       // 0x0000000141D67CD0
Record_14009A8A0* sub_000000014009A8A0(uint8_t nVersion, int nId);             // 0x000000014009A8A0
struct Panel_140D18210;
void sub_0000000140D18210(Panel_140D18210* pField, unsigned char nValue);   // 0x0000000140D18210
void sub_00000001406B1890(void* pOwner, int nIndex, void* pArg1, void* pArg2); // 0x00000001406B1890

// 0x0000000140CB9170
void sub_0000000140CB9170(Object_140CB9170* pObject, short pUnused, int nId)
{
    Record_14009A8A0* pRecord = sub_000000014009A8A0(g_0000000141D67CD0, nId);
    int nKey = pRecord->wUnk30;
    sub_0000000140D18210((Panel_140D18210*)&pObject->pItems, (unsigned char)nKey);
    pObject->pController->Slot23();
    unsigned long long nCount = pObject->nItems;
    int i = 0;
    for (; i < nCount; ++i)
    {
        if (pObject->pItems[i].nKey == nKey)
            break;
    }
    if ((unsigned long long)i == nCount)
        return;
    sub_00000001406B1890(Get_L(pObject->pController), i, nullptr, nullptr);
}
