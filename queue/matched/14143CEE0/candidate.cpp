extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int a[4]; } __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" void _mm_storeu_si128(__m128i* pDest, __m128i vValue);

struct HINSTANCE__;

// The library slot: the module handle and a second pointer, both cleared at first use.
struct Library_14143CEE0
{
    HINSTANCE__* hModule;   // 0x00
    void* pProc;            // 0x08
};

extern HINSTANCE__* g_0000000142622188;   // 0x0000000142622188
// iblis: differs the slot as a whole (handle and the pointer after it), cleared with one 16-byte store

void sub_00000001415DB390();   // 0x00000001415DB390
// iblis: differs the static's destructor (FreeLibrary on the handle); LTCG folded its this pointer to the global

struct Initializer_14143CEE0
{
    Initializer_14143CEE0()
    {
        _mm_storeu_si128((__m128i*)&g_0000000142622188, _mm_setzero_si128());
        atexit(sub_00000001415DB390);
    }
};

// Returns the library slot, clearing it and registering its unload at exit on first use.
// 0x000000014143CEE0
Library_14143CEE0* sub_000000014143CEE0()
{
    static Initializer_14143CEE0 s_tInit;
    return ((Library_14143CEE0*)&g_0000000142622188);
}
