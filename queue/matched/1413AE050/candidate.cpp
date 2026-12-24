extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int a[4]; } __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" void _mm_storeu_si128(__m128i* pDest, __m128i vValue);

struct HINSTANCE__;

// The library slot: the module handle and a second pointer, both cleared at first use.
struct Library_1413AE050
{
    HINSTANCE__* hModule;   // 0x00
    void* pProc;            // 0x08
};

extern HINSTANCE__* g_00000001425325F0;   // 0x00000001425325F0

void sub_000000014154CAC0();   // 0x000000014154CAC0
// iblis: differs the static's destructor (FreeLibrary on the handle); LTCG folded its this pointer to the global

struct Initializer_1413AE050
{
    Initializer_1413AE050()
    {
        _mm_storeu_si128((__m128i*)&g_00000001425325F0, _mm_setzero_si128());
        atexit(sub_000000014154CAC0);
    }
};

// Returns the library slot, clearing it and registering its unload at exit on first use.
// 0x00000001413AE050
Library_1413AE050* sub_00000001413AE050()
{
    static Initializer_1413AE050 s_tInit;
    return ((Library_1413AE050*)&g_00000001425325F0);
}
