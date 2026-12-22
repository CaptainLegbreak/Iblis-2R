extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int a[4]; } __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" void _mm_storeu_si128(__m128i* pDest, __m128i vValue);


// The static object: an index that starts at -1, a count and three cleared words.
struct Object_1402C2620
{
    int n00;                        // 0x00
    int n04;                        // 0x04
    void* a08[2];                   // 0x08
    void* p18;                      // 0x18
};

extern Object_1402C2620 g_0000000141F8D820;   // 0x0000000141F8D820

void sub_00000001415B3110();   // 0x00000001415B3110
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

struct Initializer_1402C2620
{
    Initializer_1402C2620()
    {
        g_0000000141F8D820.n00 = -1;
        g_0000000141F8D820.n04 = 0;
        _mm_storeu_si128((__m128i*)g_0000000141F8D820.a08, _mm_setzero_si128());
        g_0000000141F8D820.p18 = 0;
        atexit(sub_00000001415B3110);
    }
};

// Returns the static object, constructing it and registering its destructor at exit on first use.
// 0x00000001402C2620
Object_1402C2620* sub_00000001402C2620()
{
    static Initializer_1402C2620 s_tInit;
    return &g_0000000141F8D820;
}
