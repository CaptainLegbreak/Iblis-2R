typedef union __declspec(intrin_type) __declspec(align(16)) __m128i {int a[4];} __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" void _mm_store_si128(__m128i*,__m128i);
extern "C" int atexit(void(*)());
void sub_000000014151F380(); // 0x000000014151F380
struct Head_14151F380 {unsigned long long nBuckets,nZero08,nZero10;float fLoad;long long nAvailable;};
struct Buffer_14151F380 {void* pData;unsigned long long nSize;long long nCapacity;};
struct sub_000000014007C160_Element;
struct Table_14151F380 {sub_000000014007C160_Element* pElements;unsigned long long nCount;long long nCapacity;};
extern Head_14151F380 g_0000000141E829D0; // 0x0000000141E829D0
extern Buffer_14151F380 g_0000000141E829F8; // 0x0000000141E829F8
extern char g_0000000141E82A10[]; // 0x0000000141E82A10
extern __declspec(align(16)) Table_14151F380 g_0000000141E83210;
extern Table_14151F380 g_0000000141E83210; // 0x0000000141E83210
struct Init_14007A390 {Init_14007A390(){
 g_0000000141E829D0.nBuckets=8;g_0000000141E829D0.nZero10=0;g_0000000141E829D0.nZero08=0;g_0000000141E829D0.fLoad=1.0f;g_0000000141E829D0.nAvailable=-1;
 g_0000000141E829F8.pData=g_0000000141E82A10;g_0000000141E829F8.nSize=0;g_0000000141E829F8.nCapacity=(long long)0x8000000000000080ull;
 // non-original: explicit aligned zero-block view preserves the observed table initialization.
 _mm_store_si128((__m128i*)&g_0000000141E83210,_mm_setzero_si128());g_0000000141E83210.nCapacity=0;
 atexit(sub_000000014151F380);
}};
// Initializes the process table and registers its verified destructor.
// 0x000000014007A390
Head_14151F380* sub_000000014007A390(){static Init_14007A390 s_Init;return &g_0000000141E829D0;}
