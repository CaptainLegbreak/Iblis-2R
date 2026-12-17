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
// Full semantic body from attempted7E5650; not independently EQUAL.
static __declspec(noinline) bool sub_00000001407E5650(String_1407E4C80** ppA,String_1407E4C80** ppB) {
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
extern int g_0000000141D38140; // 0x141D38140
struct Entry_140EF09F0{int id,pad,value;};struct Object_140EF09F0{char gap0[16];Entry_140EF09F0*entries;unsigned count;char gap1[0x26-0x1c];unsigned char flag;char gap2;int value;float factor;char gap3[16];String_1407E4C80*text;char gap4[4];int state;};
// non-original: inferred equality object view and full close-but-unmatched helper body supplies normal LTCG clobber knowledge.
// 0x140EF09F0
bool sub_0000000140EF09F0(Object_140EF09F0*a,Object_140EF09F0*b){if(!sub_00000001407E5650(&a->text,&b->text))return false;auto state=g_0000000141D38140;if((a->state!=state)!=(b->state!=state))return false;if(a->flag!=b->flag||a->value!=b->value||a->factor!=b->factor||a->count!=b->count)return false;for(unsigned i=0;i<a->count;++i){if(a->entries[i].value!=b->entries[i].value||a->entries[i].id!=b->entries[i].id)return false;}return true;}
