typedef union __declspec(intrin_type) __declspec(align(16)) __m128i{int a[4];}__m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_set_epi64x(long long,long long);
extern "C" int atexit(void(*)());
void sub_00000001415B4450(); // 0x00000001415B4450
struct Record_51A070{unsigned long long opaque,count;__m128i values;};
struct State_51A070{__m128i blocks[15];Record_51A070 records[3];};
extern State_51A070 g_0000000141F963C0; // 0x0000000141F963C0
// Non-original typed zero-block model of observed singleton. Each record's first8 bytes are untouched natively, not initialized here.
// Existing native atexit thunk bound explicitly by initializer token, no invented destructor.
struct Initialize_51A070{Initialize_51A070(){auto&p=g_0000000141F963C0;p.blocks[0]=_mm_set_epi64x(0,0);p.blocks[1]=_mm_setzero_si128();p.blocks[2]=_mm_set_epi64x(0,0);p.blocks[3]=_mm_setzero_si128();p.blocks[4]=_mm_set_epi64x(0,0);p.blocks[5]=_mm_setzero_si128();p.blocks[6]=_mm_set_epi64x(0,0);p.blocks[7]=_mm_setzero_si128();p.blocks[8]=_mm_set_epi64x(0,0);p.blocks[9]=_mm_setzero_si128();p.blocks[10]=_mm_set_epi64x(0,0);p.blocks[11]=_mm_setzero_si128();p.blocks[12]=_mm_set_epi64x(0,0);p.blocks[13]=_mm_setzero_si128();p.blocks[14]=_mm_set_epi64x(0,0);p.records[0].count=0;p.records[0].values=_mm_set_epi64x(0,0);p.records[1].count=0;p.records[1].values=_mm_setzero_si128();p.records[2].count=0;p.records[2].values=_mm_set_epi64x(0,0);atexit(sub_00000001415B4450);}};
// 0x000000014051A070
State_51A070*sub_000000014051A070(){static Initialize_51A070 initialize;return &g_0000000141F963C0;}


