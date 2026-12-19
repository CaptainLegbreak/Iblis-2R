#include "D2Assert.h"
// Calls a callback on every unit in the game's list that passes the filter (default: type 4), after the
// anti-tamper check that the callback lives inside the game module (a failed check reads address 0).
extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

void sub_0000000140078480(unsigned char* pByte);   // 0x0000000140078480
void sub_0000000140078490(unsigned char* pByte);   // 0x0000000140078490

struct ModuleRange_14030CFD0
{
    unsigned long long nBase;               // 0x00
    unsigned long long nSize;               // 0x08
};

struct Guard_14030CFD0
{
    unsigned char pad00[0x11];
    unsigned char nExpected;                // 0x11
};

extern const unsigned char g_0000000141717CC8[16];   // 0x0000000141717CC8
extern const unsigned char g_0000000141717CE8[16];   // 0x0000000141717CE8
extern ModuleRange_14030CFD0* g_0000000141D68230;   // 0x0000000141D68230
extern Guard_14030CFD0* g_0000000141D68208;   // 0x0000000141D68208

struct Unit_14030CFD0
{
    int nUnused00;                          // 0x000
    int nType;                              // 0x004
    unsigned char pad008[0x658 - 0x008];
    Unit_14030CFD0* pNext;                  // 0x658
};

struct Game_14030CFD0
{
    unsigned char pad000[0x138];
    Unit_14030CFD0* pUnits;                 // 0x138
};

typedef void (*UnitCallback_14030CFD0)(Unit_14030CFD0* pUnit, void* pContext);
typedef bool (*UnitFilter_14030CFD0)(Unit_14030CFD0* pUnit);

__forceinline unsigned char Encode_14030CFD0(unsigned char n)
{
    n = _rotl8((unsigned char)(_rotr8(n, 3) ^ 0xC7), 3);
    unsigned long long nIndex = n ^ 0xCEull;
    return (unsigned char)((g_0000000141717CC8[nIndex >> 4] << 4) | g_0000000141717CC8[nIndex & 0xF]);
}

struct GuardByte_14030CFD0
{
    unsigned char n;
    __forceinline GuardByte_14030CFD0(unsigned char nValue) : n(Encode_14030CFD0(nValue)) {}
};

__forceinline unsigned char Decode_14030CFD0(unsigned char n)
{
    unsigned char d = (unsigned char)((g_0000000141717CE8[n >> 4] << 4) | g_0000000141717CE8[n & 0xF]);
    d ^= 0xCE;
    return _rotl8((unsigned char)(_rotr8(d, 3) ^ 0xC7), 3);
}

// 0x000000014030CFD0
void sub_000000014030CFD0(Game_14030CFD0* pGame, UnitCallback_14030CFD0 pfnCallback, void* pContext, UnitFilter_14030CFD0 pfnFilter)
{
    D2_ASSERT(pGame);

    GuardByte_14030CFD0 code = !pfnCallback ? GuardByte_14030CFD0(0x69)
        : !g_0000000141D68230 ? GuardByte_14030CFD0(0x68)
        : GuardByte_14030CFD0(((unsigned long long)pfnCallback < g_0000000141D68230->nBase + g_0000000141D68230->nSize
            && (unsigned long long)pfnCallback >= g_0000000141D68230->nBase) ? 0x69 : 0x68);
    sub_0000000140078480(&code.n);
    code.n = (unsigned char)(code.n + 4);
    code.n = (unsigned char)(code.n - 4);
    sub_0000000140078490(&code.n);
    if (Decode_14030CFD0(code.n) != g_0000000141D68208->nExpected)
        *(volatile unsigned char*)nullptr;

    for (Unit_14030CFD0* pUnit = pGame->pUnits; pUnit; pUnit = pUnit->pNext)
    {
        bool bMatch;
        if (pfnFilter)
            bMatch = pfnFilter(pUnit);
        else
            bMatch = pUnit->nType == 4;
        if (bMatch)
            pfnCallback(pUnit, pContext);
    }
}
