typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;
extern "C" __m128i _mm_loadu_si128(const __m128i*);
extern "C" __m128i _mm_cmpeq_epi8(__m128i,__m128i);
extern "C" int _mm_movemask_epi8(__m128i);
struct String_1407E4C80 {
    char aHeader[16]; unsigned int nLength:30; unsigned int nReserved:1; unsigned int bExternal:1; char aPadding[12];
    union { char* pExternal; char aStorage[16]; };
    char* Data() { char* p=aStorage; if(bExternal) p=pExternal; return p; }
};
// non-original: shared early failure label preserves the observed compare layout.
// Compares two shared strings, treating absent strings as empty.
// 0x00000001407E5650
bool sub_00000001407E5650(String_1407E4C80** ppA,String_1407E4C80** ppB) {
    String_1407E4C80* pA=*ppA;
    String_1407E4C80* pB=*ppB;
    if((bool)((pA!=nullptr)&(pB!=nullptr))) {
        const char* a=pA->Data();
        const char* b=pB->Data();
        unsigned int nLength=pA->nLength;
        if(nLength!=pB->nLength) { not_equal: return false; }
        if(a==b) return true;
        if(*a!=*b) goto not_equal;
        if(nLength>=16) {
            do {
                if(_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_loadu_si128((const __m128i*)b),*(const __m128i*)a))!=0xFFFF) goto not_equal;
                nLength-=sizeof(__m128i); a+=16;b+=16;
            } while((int)nLength>=16);
        }
        if(!nLength) return true;
        unsigned int nMask=_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_loadu_si128((const __m128i*)b),*(const __m128i*)a));
        return ~(nMask|(~0u<<nLength))==0;
    }
    if(pA) return !*(char*)pA->Data();
    if(pB) return !*(char*)pB->Data();
    return true;
}
