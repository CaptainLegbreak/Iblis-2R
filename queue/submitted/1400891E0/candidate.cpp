typedef union __declspec(intrin_type) __declspec(align(16)) __m128i {int a[4];} __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" void _mm_store_si128(__m128i*,__m128i);
extern "C" int atexit(void(*)());
void sub_00000001415ADA70(); // 0x00000001415ADA70
struct Head_1415ADA70 {unsigned long long nBuckets,nZero08,nZero10;float fLoad;long long nAvailable;};
struct Buffer_1415ADA70 {void* pData;unsigned long long nSize;long long nCapacity;};
struct sub_000000014008B200_Element;
struct Table_1415ADA70 {sub_000000014008B200_Element* pElements;unsigned long long nCount;long long nCapacity;};
extern Head_1415ADA70 g_0000000141F71C70; // 0x0000000141F71C70
extern Buffer_1415ADA70 g_0000000141F71C98; // 0x0000000141F71C98
extern char g_0000000141F71CB0[]; // 0x0000000141F71CB0
extern __declspec(align(16)) Table_1415ADA70 g_0000000141F724B0;
extern Table_1415ADA70 g_0000000141F724B0; // 0x0000000141F724B0
struct Init_1400891E0 {Init_1400891E0(){
 g_0000000141F71C70.nBuckets=8;g_0000000141F71C70.nZero10=0;g_0000000141F71C70.nZero08=0;g_0000000141F71C70.fLoad=1.0f;g_0000000141F71C70.nAvailable=-1;
 g_0000000141F71C98.pData=g_0000000141F71CB0;g_0000000141F71C98.nSize=0;g_0000000141F71C98.nCapacity=(long long)0x8000000000000080ull;
 // non-original: explicit aligned zero-block view preserves the observed table initialization.
 _mm_store_si128((__m128i*)&g_0000000141F724B0,_mm_setzero_si128());g_0000000141F724B0.nCapacity=0;
 atexit(sub_00000001415ADA70);
}};
// Initializes the process table and registers its verified destructor.
// 0x00000001400891E0
Head_1415ADA70* sub_00000001400891E0(){static Init_1400891E0 s_Init;return &g_0000000141F71C70;}
