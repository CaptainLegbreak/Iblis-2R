typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float a[4]; } __m128;
extern "C" __m128 _mm_setzero_ps();
extern "C" void _mm_storeu_ps(float*,__m128);
extern "C" void* memcpy(void*,const void*,unsigned long long);
extern "C" long _InterlockedIncrement(volatile long*);
#pragma intrinsic(memcpy,_InterlockedIncrement)
typedef void* (*AllocHook_140772820)(unsigned long long,unsigned long long,int);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long,unsigned long long,int); // 0x0000000140771E50
extern const char g_00000001416686B0[]; // 0x00000001416686B0
struct StringData_140773860 {
    const void* pVtbl; volatile long nRefs,nWeak; int nPackedLength; char pad14[12]; union { char* pExternal; char aStorage[16]; };
    char* Data() { return nPackedLength<0 ? pExternal : aStorage; }
};
// non-original: the nontrivial shared-reference result uses caller storage; its destructor is outside this unit.
struct String_1407737E0 {
    StringData_140773860* pData;
    explicit String_1407737E0(StringData_140773860* p) : pData(p) { if(p) _InterlockedIncrement(&p->nRefs); }
    String_1407737E0(const String_1407737E0& r) : String_1407737E0(r.pData) {}
    ~String_1407737E0();
};
// non-original: extracted record creation retains the construction/copy lifetime seen by the public constructor.
__forceinline StringData_140773860* CreateSharedData(const char* pText,unsigned int nLength) {
    if(nLength) {
        const unsigned long long nMask=0xFFFFFFF0ull;
        const unsigned long long nSize=((nLength+16u)&nMask)+32;
        void* pMemory=g_0000000141CF8060 ? g_0000000141CF8060(nSize,16,0) : sub_0000000140771E50(nSize,16,0);
        if(pMemory) {
            StringData_140773860* pData=(StringData_140773860*)pMemory;
            pData->nPackedLength=(int)nLength;
            pData->nRefs=0;pData->nWeak=0;
            pData->pVtbl=g_00000001416686B0;
            char* pBytes=(int)nLength<0 ? pData->pExternal : pData->aStorage;
            _mm_storeu_ps((float*)(pBytes+((unsigned long long)nLength&nMask)),_mm_setzero_ps());
            if(pText) {
                if(nLength<16) {
                    unsigned int nSmall=nLength;
                    char* pEnd=pBytes+nLength;
                    const char* pSourceEnd=pText+nLength;
                    do { *--pEnd=*--pSourceEnd; --nSmall; } while(nSmall);
                } else memcpy(pBytes,pText,nLength);
            }
            return pData;
        }
    }
    return nullptr;
}
// Builds a shared string value directly in the caller's result storage.
// 0x0000000140773860
String_1407737E0 sub_0000000140773860(const char* pText,unsigned int nLength)
// iblis: differs the nontrivial result supplies the physical first output pointer used by earlier void declarations
{
    return String_1407737E0(CreateSharedData(pText,nLength));
}
