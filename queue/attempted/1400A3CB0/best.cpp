#include <new>
#include <xmmintrin.h>
struct String_140035890 {
    char* pData; unsigned long long nSize,nCapacity; char aBuffer[16];
    String_140035890(const char*,unsigned long long); // 0x000000014005CDA0
    // iblis: differs this models the verified in-place string constructor's physical this parameter
};
struct Payload_1413832F0;
struct IPayload_1400A3CB0 { virtual void Destroy(int nFlags); };
union Tagged14005F1C0 { unsigned char bHeap:1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Payload_1413832F0 {
    unsigned long long nValue; union { char aStorage[32]; unsigned long long aWords[4]; };
    Payload_1413832F0() { aWords[0]=0;aWords[1]=0;aWords[2]=0;aWords[3]=0;nValue=1; }
    Payload_1413832F0(const Payload_1413832F0&); // 0x000000014008D6F0
    IPayload_1400A3CB0* Get() { return (*(unsigned char*)&nValue&1) ? (IPayload_1400A3CB0*)(nValue&~1ull) : (IPayload_1400A3CB0*)this; }
    __forceinline ~Payload_1413832F0() { if(IPayload_1400A3CB0* p=Get()) { p->Destroy(0); sub_000000014005F1C0((Tagged14005F1C0*)this); } }
};
extern const char g_000000014171A5A0[]; // 0x000000014171A5A0
extern void* g_000000014171A028[]; // 0x000000014171A028
extern void* g_0000000141719F68[]; // 0x0000000141719F68
struct ZeroBlock_1400A3CB0 { float a[4]; ZeroBlock_1400A3CB0() { _mm_storeu_ps(a,_mm_setzero_ps()); } };
struct EmptyCallback_1400A3CB0 { const void* pVtbl; char pad08[32]; EmptyCallback_1400A3CB0() : pVtbl(g_000000014171A028) {} };
struct OtherCallback_1400A3CB0 { const void* pVtbl; char pad08[32]; OtherCallback_1400A3CB0() : pVtbl(g_0000000141719F68) {} };
inline unsigned long long NameLength_1400A3CB0(const char* pName) { if(!*pName) return 0; unsigned long long n=~0ull; do { ++n; } while(pName[n]); return n; }
struct Object_1400A3CB0 {
    const void* pVtbl; bool b08; char pad09[3]; int n0C;
    ZeroBlock_1400A3CB0 t10,t20; int n30; char pad34[4]; bool b38; char pad39[7]; bool b40; char pad41[7];
    String_140035890 tName; bool b70; char pad71[7]; Payload_1413832F0 tPayload,tEmpty;
    EmptyCallback_1400A3CB0 tC8,tF0,t118; OtherCallback_1400A3CB0 t140;
    Object_1400A3CB0(const char*,Payload_1413832F0);
};
// non-original: explicit in-place construction spells the physical object and consumed payload pointer ABI.
// 0x00000001400A3CB0
Object_1400A3CB0* sub_00000001400A3CB0(Object_1400A3CB0* pThis,const char* pName,Payload_1413832F0* pInput) {
 pThis->b08=false;pThis->pVtbl=g_000000014171A5A0;pThis->n0C=0;
 _mm_storeu_ps(pThis->t10.a,_mm_setzero_ps());_mm_storeu_ps(pThis->t20.a,_mm_setzero_ps());
 pThis->n30=0;pThis->b38=false;pThis->b40=false;
 new(&pThis->tName) String_140035890(pName,NameLength_1400A3CB0(pName));
 pThis->b70=false;new(&pThis->tPayload) Payload_1413832F0(*pInput);
 new(&pThis->tEmpty) Payload_1413832F0;
 new(&pThis->tC8) EmptyCallback_1400A3CB0;new(&pThis->tF0) EmptyCallback_1400A3CB0;new(&pThis->t118) EmptyCallback_1400A3CB0;new(&pThis->t140) OtherCallback_1400A3CB0;
 pInput->~Payload_1413832F0();return pThis;
}
