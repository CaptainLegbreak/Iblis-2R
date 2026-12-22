// Panel close callback for panel 0xFE: if the panel is still open, re-registers itself for the next id the
// panel table gives; otherwise clears the flag and the stored callback (with the inlined anti-tamper check that
// the callback lives inside the game module) and refreshes the stash panel for the player unit.
extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

// The bodies verified for 0x0000000140078480 and 0x0000000140078490, here because the caller was compiled
// knowing which registers they leave alone (LTCG).
// 0x0000000140078480
static __declspec(noinline) void sub_0000000140078480(unsigned char* pByte)
{
    unsigned char n = _rotr8(*pByte, 3);
    n ^= 0xD0;
    n -= 0x45;
    *pByte = _rotr8(n, 2);
}

// 0x0000000140078490
static __declspec(noinline) void sub_0000000140078490(unsigned char* pByte)
{
    unsigned char n = _rotl8(*pByte, 2);
    n += 0x45;
    n ^= 0xD0;
    *pByte = _rotl8(n, 3);
}

struct Unit;
struct Guard_140138250
{
    unsigned char pad00[0x11];
    unsigned char nExpected;                // 0x11
};

static const unsigned char g_0000000141717CE8[16] = { 0x0F, 0x05, 0x03, 0x07, 0x0A, 0x01, 0x06, 0x0B, 0x04, 0x02, 0x0E, 0x0C, 0x00, 0x0D, 0x09, 0x08 };
extern Guard_140138250* g_0000000141D68208;   // 0x0000000141D68208

typedef void (*Callback_1401735E0)();
extern Callback_1401735E0 g_0000000141ED9E18;   // 0x0000000141ED9E18
extern bool g_0000000141EDAEA0;   // 0x0000000141EDAEA0
extern unsigned short g_0000000141EDAEAC;   // 0x0000000141EDAEAC
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0

unsigned short sub_0000000140172A40(unsigned short nId);   // 0x0000000140172A40
void* sub_0000000140172100();   // 0x0000000140172100
void sub_0000000140138340(void* pPanel, unsigned short nId, Callback_1401735E0 pfnCallback);   // 0x0000000140138340
void sub_0000000140138250(Callback_1401735E0 pfnCallback);   // 0x0000000140138250
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140174180(unsigned char nValue);   // 0x0000000140174180
// iblis: differs here it is called with the panel's byte in cl, which 0x1401740F0's tail call leaves as it found it

__forceinline unsigned char Decode_140138250(unsigned char n)
{
    unsigned char d = (unsigned char)((g_0000000141717CE8[n >> 4] << 4) | g_0000000141717CE8[n & 0xF]);
    d ^= 0xCE;
    return _rotl8((unsigned char)(_rotr8(d, 3) ^ 0xC7), 3);
}

__forceinline void ClearCallback_140172B80(unsigned char nGuard)
{
    Callback_1401735E0 pfnCallback = nullptr;
    g_0000000141ED9E18 = pfnCallback;
    nGuard = 0xEE;   // 0x69 encoded
    sub_0000000140078480(&nGuard);
    *(volatile unsigned char*)&nGuard = nGuard;
    sub_0000000140078490(&nGuard);
    if (Decode_140138250(nGuard) == g_0000000141D68208->nExpected)
        *(volatile unsigned char*)pfnCallback;
}


// 0x0000000140172B80
bool sub_0000000140172B80(void* pArg1, void* pArg2, void* pArg3)
{
    if (g_0000000141EDAEA0 == true)
    {
        unsigned short nId = sub_0000000140172A40(g_0000000141EDAEAC);
        if (nId != 0xFFFF && sub_0000000140172100())
        {
            g_0000000141EDAEAC = nId;
            sub_0000000140138340(sub_0000000140172100(), nId, (Callback_1401735E0)&sub_0000000140172B80);
            sub_0000000140138250((Callback_1401735E0)&sub_0000000140172B80);
            return true;
        }
    }
    g_0000000141EDAEA0 = false;
    ClearCallback_140172B80(0);
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
        if (!pUnit)
        {
            sub_0000000140174180(0);
            return true;
        }
        sub_0000000140174180(*((unsigned char*)pUnit + 0x1BD));
    }
    else
    {
        sub_0000000140174180(g_0000000141D67CD0);
    }
    return true;
}
