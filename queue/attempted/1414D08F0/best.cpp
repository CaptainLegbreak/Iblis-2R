// Checks an RSA PKCS#1 v1.5 signature over a 32-byte hash: recovers the signed block, builds the expected one, and
// compares the two without leaving early.
#include <malloc.h>


extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
struct RsaKey_1414D08F0
{
    void* p00;                              // 0x00
    unsigned long long nBytes;              // 0x08
};
struct View_1414D08F0
{
    const unsigned char* pData;             // 0x00
    unsigned long long nSize;               // 0x08
};
bool sub_00000001414D07B0(const RsaKey_1414D08F0* pKey, const unsigned char* pSignature, unsigned char* pOut);   // 0x00000001414D07B0
bool sub_00000001414D06E0(const unsigned char* pHash, void* pUnused, const unsigned char* pPrefix, unsigned long long nPrefix, unsigned char* pOut, unsigned long long nOut);   // 0x00000001414D06E0

static __forceinline bool ConstantTimeEqual(const unsigned char* pA, const unsigned char* pB, unsigned long long nSize)
{
    unsigned long long nDiff = 0;
    for (; nSize >= 8; nSize -= 8)
    {
        nDiff |= *(const unsigned long long*)pA - *(const unsigned long long*)pB;
        pA += 8;
        pB += 8;
    }
    for (; nSize; --nSize)
    {
        nDiff |= (unsigned long long)*pA - (unsigned long long)*pB;
        ++pA;
        ++pB;
    }
            for (int nNone = 0; nNone < 0; ++nNone) {}
    return !(((0 - nDiff) >> 63) | (nDiff >> 63));
}

// 0x00000001414D08F0
bool sub_00000001414D08F0(Par_E<const RsaKey_1414D08F0*> pKey_c, Par_E<const unsigned char*> pHash_c, Par_E<unsigned long long> nHash_c, Par_E<const View_1414D08F0*> pPrefix_c, Par_E<const unsigned char*> pSignature_c)
{
    const unsigned long long nBytes = pKey_c.n->nBytes;
    unsigned char* pExpected = (unsigned char*)_alloca(nBytes);
    unsigned char* pActual = (unsigned char*)_alloca(nBytes);
    if (!sub_00000001414D07B0(pKey_c.n, pSignature_c.n, pActual))
        return false;
    if (!sub_00000001414D06E0(pHash_c.n, nullptr, pPrefix_c.n->pData, pPrefix_c.n->nSize, pExpected, pKey_c.n->nBytes))
        return false;
    return ConstantTimeEqual(pActual, pExpected, pKey_c.n->nBytes);
}
