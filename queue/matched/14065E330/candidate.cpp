typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int a[4]; } __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_set_epi64x(long long,long long);
extern "C" void _mm_store_si128(__m128i*,__m128i);
extern "C" int atexit(void(*)());
void sub_00000001415B6B90(); // 0x00000001415B6B90
struct Buffer { void* pData; unsigned long long nCount; long long nCapacity; };
extern int g_0000000141F9C160; // 0x0000000141F9C160
extern char g_0000000141F9C168[]; // 0x0000000141F9C168
extern Buffer g_0000000142056460; // 0x0000000142056460
extern char g_0000000142056478[]; // 0x0000000142056478
extern char g_0000000142058478[]; // 0x0000000142058478
extern char g_000000014205BBC0[]; // 0x000000014205BBC0
extern char g_000000014205F308[]; // 0x000000014205F308
extern __declspec(align(16)) char g_000000014205FBD0[];
// Plain redeclaration supplies the marker to the parser; the storage alignment is established above.
extern char g_000000014205FBD0[]; // 0x000000014205FBD0
extern char g_000000014205FBF0[]; // 0x000000014205FBF0
extern char g_000000014205FC08[]; // 0x000000014205FC08
extern int g_000000014205FC20; // 0x000000014205FC20
extern Buffer g_000000014205FC28; // 0x000000014205FC28
extern char g_000000014205FC40[]; // 0x000000014205FC40
extern bool g_000000014205FC50; // 0x000000014205FC50
struct ListHead_14065E330 { ListHead_14065E330* pNext; ListHead_14065E330* pPrev; unsigned long long nCount; };
inline void ResetList_14065E330(char* pMemory) { ListHead_14065E330* p=(ListHead_14065E330*)pMemory; p->pNext=p; p->pPrev=p; p->nCount=0; }
struct Initializer_14065E330 {
    __forceinline Initializer_14065E330() {
        g_0000000141F9C160=8;
        ((unsigned long long*)g_0000000141F9C168)[0]=0;((unsigned long long*)g_0000000141F9C168)[1]=0;
        g_0000000142056460.pData=g_0000000142056478;
        g_0000000142056460.nCount=0;
        g_0000000142056460.nCapacity=(long long)0x8000000000000400ull;
        ((unsigned long long*)g_0000000142058478)[0]=0;((unsigned long long*)g_0000000142058478)[1]=0;
        ((unsigned long long*)g_000000014205BBC0)[0]=0;((unsigned long long*)g_000000014205BBC0)[1]=0;
        ((unsigned long long*)g_000000014205F308)[0]=0;((unsigned long long*)g_000000014205F308)[1]=0;
        // non-original: SSE storage spells the observed aligned zero-block initialization.
        _mm_store_si128((__m128i*)g_000000014205FBD0,_mm_set_epi64x(0,0));
        _mm_store_si128((__m128i*)(g_000000014205FBD0+16),_mm_setzero_si128());
        ResetList_14065E330(g_000000014205FBF0);
        ResetList_14065E330(g_000000014205FC08);
        g_000000014205FC20=0;
        g_000000014205FC28.pData=g_000000014205FC40;
        g_000000014205FC28.nCount=0;
        g_000000014205FC28.nCapacity=(long long)0x800000000000000Full;
        g_000000014205FC40[0]=0;
        g_000000014205FC50=false;
        atexit(sub_00000001415B6B90);
    }
};
// Initializes the global registry and registers its verified at-exit destructor.
// 0x000000014065E330
void* sub_000000014065E330() { static Initializer_14065E330 s_Init; return &g_0000000141F9C160; }

