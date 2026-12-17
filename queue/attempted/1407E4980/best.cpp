typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float a[4]; } __m128;
extern "C" __m128 _mm_setzero_ps();
extern "C" void _mm_storeu_ps(float*,__m128);
extern "C" void* memcpy(void*,const void*,unsigned long long);
extern "C" long _InterlockedIncrement(volatile long*);
#pragma intrinsic(memcpy,_InterlockedIncrement)
typedef void* (*AllocHook_1407E3940)(unsigned long long,unsigned long long,int);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long,unsigned long long,int); // 0x00000001407E2F70
extern const char g_00000001417557E0[]; // 0x00000001417557E0
struct StringData_1407E4980 {
    const void* pVtbl; volatile long nRefs,nWeak; int nPackedLength; char pad14[12]; union { char* pExternal; char aStorage[16]; };
    char* Data() { return nPackedLength<0 ? pExternal : aStorage; }
};
// non-original: the nontrivial shared-reference result uses caller storage; its destructor is outside this unit.
struct String_1407E4900 {
    StringData_1407E4980* pData;
    explicit String_1407E4900(StringData_1407E4980* p) : pData(p) { if(p) _InterlockedIncrement(&p->nRefs); }
    String_1407E4900(const String_1407E4900& r) : String_1407E4900(r.pData) {}
    ~String_1407E4900();
};
// non-original: extracted record creation retains the construction/copy lifetime seen by the public constructor.
__forceinline StringData_1407E4980* CreateSharedData(const char* pText,unsigned int nLength) {
    if(nLength) {
        const unsigned long long nMask=0xFFFFFFF0ull;
        const unsigned long long nSize=((nLength+16u)&nMask)+32;
        void* pMemory=g_0000000141DE7268 ? g_0000000141DE7268(nSize,16,0) : sub_00000001407E2F70(nSize,16,0);
        if(pMemory) {
            StringData_1407E4980* pData=(StringData_1407E4980*)pMemory;
            pData->nPackedLength=(int)nLength;
            pData->nRefs=0;pData->nWeak=0;
            pData->pVtbl=g_00000001417557E0;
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
// 0x00000001407E4980
String_1407E4900 sub_00000001407E4980(const char* pText,unsigned int nLength)
// iblis: differs the nontrivial result supplies the physical first output pointer used by earlier void declarations
{
    return String_1407E4900(CreateSharedData(pText,nLength));
}
