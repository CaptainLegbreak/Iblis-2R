typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int a[4]; } __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_set_epi64x(long long,long long);
extern "C" void _mm_store_si128(__m128i*,__m128i);
extern "C" int atexit(void(*)());
void sub_0000000141528410(); // 0x0000000141528410
struct Buffer { void* pData; unsigned long long nCount; long long nCapacity; };
extern int g_0000000141EACD50; // 0x0000000141EACD50
extern char g_0000000141EACD58[]; // 0x0000000141EACD58
extern Buffer g_0000000141F67050; // 0x0000000141F67050
extern char g_0000000141F67068[]; // 0x0000000141F67068
extern char g_0000000141F69068[]; // 0x0000000141F69068
extern char g_0000000141F6C7B0[]; // 0x0000000141F6C7B0
extern char g_0000000141F6FEF8[]; // 0x0000000141F6FEF8
extern __declspec(align(16)) char g_0000000141F707C0[];
// Plain redeclaration supplies the marker to the parser; the storage alignment is established above.
extern char g_0000000141F707C0[]; // 0x0000000141F707C0
extern char g_0000000141F707E0[]; // 0x0000000141F707E0
extern char g_0000000141F707F8[]; // 0x0000000141F707F8
extern int g_0000000141F70810; // 0x0000000141F70810
extern Buffer g_0000000141F70818; // 0x0000000141F70818
extern char g_0000000141F70830[]; // 0x0000000141F70830
extern bool g_0000000141F70840; // 0x0000000141F70840
struct ListHead_1405EE970 { ListHead_1405EE970* pNext; ListHead_1405EE970* pPrev; unsigned long long nCount; };
inline void ResetList_1405EE970(char* pMemory) { ListHead_1405EE970* p=(ListHead_1405EE970*)pMemory; p->pNext=p; p->pPrev=p; p->nCount=0; }
struct Initializer_1405EE970 {
    __forceinline Initializer_1405EE970() {
        g_0000000141EACD50=8;
        ((unsigned long long*)g_0000000141EACD58)[0]=0;((unsigned long long*)g_0000000141EACD58)[1]=0;
        g_0000000141F67050.pData=g_0000000141F67068;
        g_0000000141F67050.nCount=0;
        g_0000000141F67050.nCapacity=(long long)0x8000000000000400ull;
        ((unsigned long long*)g_0000000141F69068)[0]=0;((unsigned long long*)g_0000000141F69068)[1]=0;
        ((unsigned long long*)g_0000000141F6C7B0)[0]=0;((unsigned long long*)g_0000000141F6C7B0)[1]=0;
        ((unsigned long long*)g_0000000141F6FEF8)[0]=0;((unsigned long long*)g_0000000141F6FEF8)[1]=0;
        // non-original: SSE storage spells the observed aligned zero-block initialization.
        _mm_store_si128((__m128i*)g_0000000141F707C0,_mm_set_epi64x(0,0));
        _mm_store_si128((__m128i*)(g_0000000141F707C0+16),_mm_setzero_si128());
        ResetList_1405EE970(g_0000000141F707E0);
        ResetList_1405EE970(g_0000000141F707F8);
        g_0000000141F70810=0;
        g_0000000141F70818.pData=g_0000000141F70830;
        g_0000000141F70818.nCount=0;
        g_0000000141F70818.nCapacity=(long long)0x800000000000000Full;
        g_0000000141F70830[0]=0;
        g_0000000141F70840=false;
        atexit(sub_0000000141528410);
    }
};
// Initializes the global registry and registers its verified at-exit destructor.
// 0x00000001405EE970
void* sub_00000001405EE970() { static Initializer_1405EE970 s_Init; return &g_0000000141EACD50; }

