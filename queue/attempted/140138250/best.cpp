// Stores a callback, then runs the anti-tamper check that the callback lives inside the game module
// (a failed check reads address 0).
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

typedef void (*Callback_140138250)();
extern Callback_140138250 g_0000000141ED9E18;   // 0x0000000141ED9E18

// 0x0000000140138250
void sub_0000000140138250(Callback_140138250 pfnCallback, unsigned char nGuard)
{
    g_0000000141ED9E18 = pfnCallback;
    if (!pfnCallback)
        nGuard = 0xEE;   // 0x69 encoded
    else if (!g_0000000141D68230)
        nGuard = 0xEF;   // 0x68 encoded
    else
        nGuard = Encode_140138250(((unsigned long long)pfnCallback < g_0000000141D68230->nBase + g_0000000141D68230->nSize
            && (unsigned long long)pfnCallback >= g_0000000141D68230->nBase) ? 0x69 : 0x68);
    sub_0000000140078480(&nGuard);
    nGuard = (unsigned char)(nGuard + 4);
    nGuard = (unsigned char)(nGuard - 4);
    sub_0000000140078490(&nGuard);
    if (Decode_140138250(nGuard) != g_0000000141D68208->nExpected)
        *(volatile unsigned char*)nullptr;
}
