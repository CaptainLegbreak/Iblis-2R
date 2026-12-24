#include <new>
#include <xmmintrin.h>
struct String_1400357E0 {
    char* pData; unsigned long long nSize,nCapacity; char aBuffer[16];
    String_1400357E0(const char*,unsigned long long); // 0x000000014005CDB0
    // iblis: differs this models the verified in-place string constructor's physical this parameter
};
struct Payload_1412F4B00;
struct IPayload_1400933B0 { virtual void Destroy(int nFlags); };
union Tagged14005F1C0 { unsigned char bHeap:1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct Payload_1412F4B00 {
    unsigned long long nValue; union { char aStorage[32]; unsigned long long aWords[4]; };
    Payload_1412F4B00() { aWords[0]=0;aWords[1]=0;aWords[2]=0;aWords[3]=0;nValue=1; }
    Payload_1412F4B00(const Payload_1412F4B00&); // 0x000000014007E0E0
    IPayload_1400933B0* Get() { return (*(unsigned char*)&nValue&1) ? (IPayload_1400933B0*)(nValue&~1ull) : (IPayload_1400933B0*)this; }
    __forceinline ~Payload_1412F4B00() { if(IPayload_1400933B0* p=Get()) { p->Destroy(0); sub_000000014005EF70((Tagged14005F1C0*)this); } }
};
extern const char g_000000014162E248[]; // 0x000000014162E248
extern void* g_000000014162DD00[]; // 0x000000014162DD00
extern void* g_000000014162DC40[]; // 0x000000014162DC40
struct ZeroBlock_1400933B0 { float a[4]; ZeroBlock_1400933B0() { _mm_storeu_ps(a,_mm_setzero_ps()); } };
struct EmptyCallback_1400933B0 { const void* pVtbl; char pad08[32]; EmptyCallback_1400933B0() : pVtbl(g_000000014162DD00) {} };
struct OtherCallback_1400933B0 { const void* pVtbl; char pad08[32]; OtherCallback_1400933B0() : pVtbl(g_000000014162DC40) {} };
inline unsigned long long NameLength_1400933B0(const char* pName) { if(!*pName) return 0; unsigned long long n=~0ull; do { ++n; } while(pName[n]); return n; }
struct Object_1400933B0 {
    const void* pVtbl; bool b08; char pad09[3]; int n0C;
    ZeroBlock_1400933B0 t10,t20; int n30; char pad34[4]; bool b38; char pad39[7]; bool b40; char pad41[7];
    String_1400357E0 tName; bool b70; char pad71[7]; Payload_1412F4B00 tPayload,tEmpty;
    EmptyCallback_1400933B0 tC8,tF0,t118; OtherCallback_1400933B0 t140;
    Object_1400933B0(const char*,Payload_1412F4B00);
};
// non-original: explicit in-place construction spells the physical object and consumed payload pointer ABI.
// 0x00000001400933B0
Object_1400933B0* sub_00000001400933B0(Object_1400933B0* pThis,const char* pName,Payload_1412F4B00* pInput) {
 pThis->b08=false;pThis->pVtbl=g_000000014162E248;pThis->n0C=0;
 _mm_storeu_ps(pThis->t10.a,_mm_setzero_ps());_mm_storeu_ps(pThis->t20.a,_mm_setzero_ps());
 pThis->n30=0;pThis->b38=false;pThis->b40=false;
 new(&pThis->tName) String_1400357E0(pName,NameLength_1400933B0(pName));
 pThis->b70=false;new(&pThis->tPayload) Payload_1412F4B00(*pInput);
 new(&pThis->tEmpty) Payload_1412F4B00;
 new(&pThis->tC8) EmptyCallback_1400933B0;new(&pThis->tF0) EmptyCallback_1400933B0;new(&pThis->t118) EmptyCallback_1400933B0;new(&pThis->t140) OtherCallback_1400933B0;
 pInput->~Payload_1412F4B00();return pThis;
}
