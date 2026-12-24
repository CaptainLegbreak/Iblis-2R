#include <intrin.h>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Fills a Mersenne Twister's state with the next 624 numbers.
extern "C" int __isa_available;   // 0x000000014198B180
struct Slot_1400AE1D0
{
    unsigned long long nAt;
    unsigned int* pState;
};
static __forceinline unsigned int& At(unsigned int* pState, unsigned long long nAt)
{
    Slot_1400AE1D0 tSlot;
    tSlot.nAt = nAt;
    tSlot.pState = pState;
    const Slot_1400AE1D0& t = tSlot;
    return t.pState[t.nAt];
}
struct Twister_1400AE1D0
{
    unsigned int aState[624];               // 0x000
    unsigned int nAt;                       // 0x9C0
};

static __forceinline unsigned int Mix(unsigned int nHigh, unsigned int nLow, unsigned int nFar)
{
    const unsigned int n = (nHigh & 0x80000000) | (nLow & 0x7FFFFFFF);
    struct
    {
        unsigned int n;
    } tHalf;
    tHalf.n = n >> 1;
    return nFar ^ tHalf.n ^ ((n & 1) * 0x9908B0DF);
}

// 0x00000001400AE1D0
void sub_00000001400AE1D0(Twister_1400AE1D0* pThis)
{
    unsigned int* const p = pThis->aState;
    for (unsigned long long i = 0; i < 227; ++i)
        p[i] = Mix(p[i], p[i + 1], p[i + 397]);
    for (unsigned long long i = 227; i < 623; ++i)
        At(p, i) = Mix(p[i], p[i + 1], p[i - 227]);
    const unsigned int nFirst = p[0];
    _ReadWriteBarrier();
    const unsigned int nMixed = (nFirst ^ p[623]) & 0x7FFFFFFF;
    pThis->nAt = 0;
    _ReadWriteBarrier();
    const unsigned int n = nMixed ^ p[623];
    p[623] = p[396] ^ (n >> 1) ^ ((n & 1) * 0x9908B0DF);
}
