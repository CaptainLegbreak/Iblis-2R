#include <iso646.h>
extern const unsigned char g_00000001415573E0[];   // 0x00000001415573E0
extern const unsigned char g_00000001415573F0[];   // 0x00000001415573F0
extern const unsigned char g_0000000141557400[];   // 0x0000000141557400
extern const unsigned char g_0000000141557410[];   // 0x0000000141557410

static __forceinline bool HasBit(const unsigned char* pBits, int i)
{
    const unsigned char nByte = i / 8; const unsigned char nBit = i % 8; return (pBits[nByte] >> nBit) & 1;
}

static const unsigned char kNone = 9;
struct Range { unsigned char a, b; };
static __forceinline void Limits(const unsigned char* pBits, unsigned char* a, unsigned char* b) { *a = 9; *b = 9; for (int i = 2; i < 9; ++i) { if (HasBit(pBits, i)) { if (*a == 9) *a = (unsigned char)i; else { *b = (unsigned char)i; return; } } } }
static __forceinline Range Limits2(const unsigned char* pBits) { Range r = { 9, 9 }; for (int i = 2; i < 9; ++i) { if (HasBit(pBits, i)) { if (r.a == 9) r.a = (unsigned char)i; else { r.b = (unsigned char)i; break; } } } return r; }
static __forceinline bool Limits3(const unsigned char* pBits, unsigned char* a, unsigned char* b) { *a = 9; *b = *a; for (int i = 2; i < 9; ++i) { if (HasBit(pBits, i)) { if (*a == 9) *a = (unsigned char)i; else { *b = (unsigned char)i; break; } } } return *a < *b; }
static __forceinline void ZoneOf(const unsigned char* pBits, unsigned char* n) { int i = 0; do { if (HasBit(pBits, i)) { *n = (unsigned char)i; return; } ++i; } while (i < 10); }
static __forceinline bool ZoneOf2(const unsigned char* pBits, unsigned char* n) { int i = 0; do { if (HasBit(pBits, i)) { *n = (unsigned char)i; return true; } ++i; } while (i < 10); return false; }
static __forceinline unsigned char ZoneOf3(const unsigned char* pBits) { int i = 0; do { if (HasBit(pBits, i)) return (unsigned char)i; ++i; } while (i < 10); return 10; }
static __forceinline unsigned char Weapon(const unsigned char* pBits, unsigned char nPosition, unsigned char nState)
{
    Range r = Limits2(pBits); const unsigned char nStart = r.a; const unsigned char nEnd = r.b;
    if (nStart >= 8 or nEnd >= 9 or nStart >= nEnd) return 0; { 
        if (nState == 5) return nPosition >= g_00000001415573F0[nStart] ? 5 : 3; if (nPosition < g_00000001415573F0[nStart]) return 3; return (nPosition >= g_0000000141557400[nEnd]) + 4;
    }
    return 0;
}

static __forceinline unsigned char Find(const unsigned char* pBits) { for (int i = 0; i < 10; ++i) if (HasBit(pBits, i)) return (unsigned char)i; return 10; }
static __forceinline bool Find2(const unsigned char* pBits, unsigned char& n) { for (int i = 0; i < 10; ++i) if (HasBit(pBits, i)) { n = (unsigned char)i; return true; } return false; }
static __forceinline unsigned char Zone(unsigned char nMode, const unsigned char* pBits, unsigned char nPosition)
{
    unsigned char n; if (!ZoneOf2(pBits, &n)) return 0; if (n >= 10) return 0; if (nMode == 0x21) return (nPosition >= g_00000001415573E0[n]) + 1; return (nPosition >= g_0000000141557410[n]) + 6;
}

// Tells what a trigger's effect is doing at this position: 1 and 2 for feedback, 3 to 5 for a weapon, 6 and 7 for vibration, 0 for none.
// 0x00000001414B1300
unsigned char sub_00000001414B1300(unsigned char nMode, const unsigned char* pBits, unsigned char nPosition, unsigned char nState)
{
    if (nMode != 0x21 and nMode != 0x26) { if (nMode == 0x25) return Weapon(pBits, nPosition, nState); return 0; } return Zone(nMode, pBits, nPosition);
}
