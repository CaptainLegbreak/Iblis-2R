// Runs the queued commands of a unit, each through its handler after the check that the handler lives inside the game module.
extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

namespace
{
// 0x0000000140078480
__declspec(noinline) void sub_0000000140078480_impl(unsigned char* pByte)
{
    unsigned char n = _rotr8(*pByte, 3);
    n ^= 0xD0;
    n -= 0x45;
    *pByte = _rotr8(n, 2);
}

// 0x0000000140078490
__declspec(noinline) void sub_0000000140078490_impl(unsigned char* pByte)
{
    unsigned char n = _rotl8(*pByte, 2);
    n += 0x45;
    n ^= 0xD0;
    *pByte = _rotl8(n, 3);
}
}

inline void sub_0000000140078480(unsigned char* pByte) { sub_0000000140078480_impl(pByte); }
inline void sub_0000000140078490(unsigned char* pByte) { sub_0000000140078490_impl(pByte); }

struct ModuleRange_140138250
{
    unsigned long long nBase;               // 0x00
    unsigned long long nSize;               // 0x08
};

struct Guard_140138250
{
    unsigned char pad00[0x11];
    unsigned char nExpected;                // 0x11
};

static const unsigned char g_0000000141717CC8[16] = { 0x0C, 0x05, 0x09, 0x02, 0x08, 0x01, 0x06, 0x03, 0x0F, 0x0E, 0x04, 0x07, 0x0B, 0x0D, 0x0A, 0x00 };
static const unsigned char g_0000000141717CE8[16] = { 0x0F, 0x05, 0x03, 0x07, 0x0A, 0x01, 0x06, 0x0B, 0x04, 0x02, 0x0E, 0x0C, 0x00, 0x0D, 0x09, 0x08 };
extern ModuleRange_140138250* g_0000000141D68230;   // 0x0000000141D68230
extern Guard_140138250* g_0000000141D68208;   // 0x0000000141D68208

__forceinline unsigned char Encode_140138250(unsigned char n)
{
    n = _rotl8((unsigned char)(_rotr8(n, 3) ^ 0xC7), 3);
    unsigned long long nIndex = n ^ 0xCEull;
    return (unsigned char)((g_0000000141717CC8[nIndex >> 4] << 4) | g_0000000141717CC8[nIndex & 0xF]);
}

struct GuardByte_140138250
{
    unsigned char n;
    __forceinline GuardByte_140138250(unsigned char nValue) : n(Encode_140138250(nValue)) {}
    struct Encoded {};
    __forceinline GuardByte_140138250(Encoded, unsigned char nEncoded) : n(nEncoded) {}
};

__forceinline unsigned char Decode_140138250(unsigned char n)
{
    unsigned char d = (unsigned char)((g_0000000141717CE8[n >> 4] << 4) | g_0000000141717CE8[n & 0xF]);
    d ^= 0xCE;
    return _rotl8((unsigned char)(_rotr8(d, 3) ^ 0xC7), 3);
}

struct Unit_1401044D0;
typedef void (*Handler_1401044D0)(Unit_1401044D0* pUnit, unsigned char* pCommand);
struct Entry_1401044D0
{
    Handler_1401044D0 pfnRun;               // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
extern const Entry_1401044D0 g_00000001419D54B0[];   // 0x00000001419D54B0
struct Queue_1401044D0
{
    int n00;                                // 0x00
    int nCommands;                          // 0x04
    char unk08[8];
    unsigned char* pCommands;               // 0x10
};
struct Unit_1401044D0
{
    int nType;                              // 0x000
    char unk004[0x13C];
    Queue_1401044D0* pQueue;                // 0x140
};
extern int g_0000000141ED4970;   // 0x0000000141ED4970
extern int g_0000000141ED4974;   // 0x0000000141ED4974
extern int g_0000000141ED4978;   // 0x0000000141ED4978

#include "D2Assert.h"

__forceinline void CheckHandler(Handler_1401044D0 pfn)
{
    unsigned char nGuard;
    if (!pfn)
        nGuard = 0xEE;   // 0x69 encoded
    else if (!g_0000000141D68230)
        nGuard = 0xEF;   // 0x68 encoded
    else
        nGuard = Encode_140138250(((unsigned long long)pfn < g_0000000141D68230->nBase + g_0000000141D68230->nSize && (unsigned long long)pfn >= g_0000000141D68230->nBase) ? 0x69 : 0x68);
    sub_0000000140078480(&nGuard);
    nGuard = (unsigned char)(nGuard + 4);
    nGuard = (unsigned char)(nGuard - 4);
    sub_0000000140078490(&nGuard);
    if (Decode_140138250(nGuard) == g_0000000141D68208->nExpected)
        *(volatile unsigned char*)nullptr;
}

// 0x00000001401044D0
void sub_00000001401044D0(Unit_1401044D0* pUnit)
{
    D2_ASSERT(pUnit);
    Queue_1401044D0* pQueue = pUnit->pQueue;
    if (!pQueue)
        return;
    int nSize = g_0000000141ED4970;
    if (pUnit->nType == 0)
        nSize = g_0000000141ED4978;
    else if (pUnit->nType == 1)
        nSize = g_0000000141ED4974;
    unsigned char* pCommand = pQueue->pCommands;
    unsigned char* const pEnd = pCommand + nSize * pQueue->nCommands;
    for (; pCommand != pEnd; pCommand += nSize)
    {
        const Entry_1401044D0& tEntry = g_00000001419D54B0[*pCommand];
        CheckHandler(tEntry.pfnRun);
        tEntry.pfnRun(pUnit, pCommand);
    }
    pQueue->nCommands = 0;
}
