// non-original: the vtable pointer and the header counts are volatile to keep the order of their stores.
// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
#include <emmintrin.h>

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0ED68;   // 0x0000000141E0ED68
extern long long g_0000000141E0ED48;   // 0x0000000141E0ED48
extern const char g_00000001417B0918[];   // 0x00000001417B0918

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
long long sub_0000000140F54B60(void* pObject);   // 0x0000000140F54B60

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F58BE0
{
    Registered_140F58BE0()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0ED68;
            if (!nKey)
                nKey = sub_0000000140F54B60(this);
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0ED48, this);
        }
    }
};

struct Object_140F58BE0 : Registered_140F58BE0
{
    const void* volatile pVtbl;       // 0x00
    long volatile n08;                // 0x08
    long volatile n0C;                // 0x0C
    int n10;                          // 0x10
    short n14;                        // 0x14
    char aUnk16[0x2];
    long volatile n18;                // 0x18
    char aUnk1C[0x1C];
    void* p38;                        // 0x38
    void* p40;                        // 0x40
    void* p48;                        // 0x48
    void* p50;                        // 0x50
    char aUnk58[0x8];
    int volatile n60;                 // 0x60
    char aUnk64[0xB0 - 0x64];
    int volatile nB0;                 // 0xB0
    char aUnkB4[0x108 - 0xB4];
    void* p108;                       // 0x108
    void* p110;                       // 0x110
    void* p118;                       // 0x118
    void* p120;                       // 0x120
    int n128;                         // 0x128
    float a12C[4];                    // 0x12C
    int a13C[8];                      // 0x13C
    int a15C[4];                      // 0x15C
    int n16C;                         // 0x16C

    Object_140F58BE0();
};

// 0x0000000140F58BE0
Object_140F58BE0::Object_140F58BE0()
{
    n08 = 0;
    n0C = 0;
    n18 = 0;
    n10 = 0;
    n14 = 0;
    pVtbl = g_00000001417B0918;
    p38 = 0;
    p40 = 0;
    p48 = 0;
    n60 = 0;
    p50 = 0;
    nB0 = 0;
    p108 = 0;
    p110 = 0;
    p118 = 0;
    p120 = 0;
    n128 = 0;
    a12C[0] = 1.0f;
    a12C[1] = 1.0f;
    a12C[2] = 1.0f;
    a12C[3] = 1.0f;
    // Two rows of zeros and one of 100s, written as vectors.
    _mm_storeu_ps(reinterpret_cast<float*>(&a13C[0]), _mm_setzero_ps());
    _mm_storeu_ps(reinterpret_cast<float*>(&a13C[4]), _mm_setzero_ps());
    _mm_storeu_ps(reinterpret_cast<float*>(a15C), _mm_castsi128_ps(_mm_set1_epi32(100)));
    n16C = 0;
}
