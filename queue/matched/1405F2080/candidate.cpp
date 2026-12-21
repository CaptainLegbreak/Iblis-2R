// 0x00000001405F2080  constructor: clears the object and stores an encoded initial value at +0x50.

#include <cstring>

extern "C" unsigned int __cdecl _rotr(unsigned int nValue, int nShift);
#pragma intrinsic(_rotr)

namespace {

// Toggles the bits of a fixed key in the value pointed to (0x140078450's verified body). It is defined here, not
// inline, so the compiler knows the call leaves xmm0 alone, as LTCG did.
__declspec(noinline) void sub_0000000140078450(unsigned int* pValue)
{
    *pValue ^= 0xC2B8453B;
}

}

static inline unsigned int EncodedInitial_1405F2080()
{
    unsigned int nValue = 0xA61123C2;
    sub_0000000140078450(&nValue);
    return _rotr(nValue, 3) ^ 0xEE;
}

struct Object_1405F2080
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08
    void* p10 = nullptr;                    // 0x10
    void* p18 = nullptr;                    // 0x18
    void* ap20[6] = {};                     // 0x20
    unsigned int n50 = EncodedInitial_1405F2080();   // 0x50
    void* ap58[11] = {};                    // 0x58
    void* pB0 = nullptr;                    // 0xB0
    void* pB8 = nullptr;                    // 0xB8
    void* pC0 = nullptr;                    // 0xC0
    unsigned char aC8[0xE4] = {};           // 0xC8
    bool b1AC;                              // 0x1AC
    void* ap1B0[6] = {};                    // 0x1B0
    int n1E0;                               // 0x1E0
    bool b1E4;                              // 0x1E4

    Object_1405F2080();
};

// 0x00000001405F2080
Object_1405F2080::Object_1405F2080()
{
    b1AC = false;
    n1E0 = 0;
    b1E4 = false;
}
