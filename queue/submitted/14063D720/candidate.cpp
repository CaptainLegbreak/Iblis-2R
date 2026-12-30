#include <string.h>

inline void* operator new(unsigned long long, void* p) { return p; }

// One presence state: its order, its kind and what it is called.
struct State_14063D720
{
    int nOrder;                             // 0x00
    int nKind;                              // 0x04
    char szName[16];                        // 0x08

    template<int N> State_14063D720(int n, int k, const char (&sz)[N]) 
    {
        memset(szName, 0, sizeof(szName));
        nOrder = n;
        nKind = k;
        memcpy(szName, sz, N - 1);
        szName[N - 1] = 0;
    }
};
struct Array_141529CC0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: storage not owned

    Array_141529CC0(void* pInline, unsigned long long n) : pData(pInline), nCount(0), nCapacity(n | 0x8000000000000000) {}
};
struct Pair_14063D720
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
    Pair_14063D720() : p00(0), p08(0), p10(0), p18(0) {}
};
struct __declspec(align(16)) Presence_14063D720
{
    Pair_14063D720 tHead;                   // 0x0000
    Array_141529CC0 tFriends;               // 0x0020
    char aInline[16][0x138];                // 0x0038
    void* p13B8;                            // 0x13B8
    void* p13C0;                            // 0x13C0
    State_14063D720 tOnline;                // 0x13C8
    State_14063D720 tBusy;                  // 0x13E0
    State_14063D720 tAway;                  // 0x13F8
    State_14063D720 tOffline;               // 0x1410

    Presence_14063D720()
        : tFriends(aInline, 16), p13B8(0), p13C0(0), tOnline(3, 0, "OnlineButton"), tBusy(2, 1, "Busy"), tAway(1, 2, "Away"),
          tOffline(0, 3, "Offline")
    {
    }
};

// non-original: the guard of a function-local static, spelled out as the compiler writes it.
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141529CC0();   // 0x0000000141529CC0
extern int g_0000000141F74B08;   // 0x0000000141F74B08
extern Presence_14063D720 g_0000000141F736E0;   // 0x0000000141F736E0

// 0x000000014063D720
Presence_14063D720* sub_000000014063D720()
{
    if (g_0000000141F74B08 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F74B08);
        if (g_0000000141F74B08 == -1)
        {
            new (&g_0000000141F736E0) Presence_14063D720();
            atexit(sub_0000000141529CC0);
            crt::_Init_thread_footer(&g_0000000141F74B08);
        }
    }
    return &g_0000000141F736E0;
}
