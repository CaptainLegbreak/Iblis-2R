// Checks a tag: rejects input of the wrong length when the key fixes one, computes the tag of the input with the
// key (0x1414272D0) and compares it with the expected one; the computed copy is wiped before it is freed.
#include <intrin.h>
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)
extern "C" void free(void* pMemory);   // 0x00000001414E8158
// iblis: differs the block is passed here

struct Bytes_141427F90
{
    unsigned char* pBegin;                  // 0x00
    unsigned char* pEnd;                    // 0x08
    unsigned char* pCapacity;               // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
struct SecureBytes_141427F90 : Bytes_141427F90
{
    ~SecureBytes_141427F90()
    {
        unsigned char* p = pBegin;
        if (p)
        {
            __stosb(p, 0, pCapacity - p);
            free(p);
            pBegin = nullptr;
            pEnd = nullptr;
            pCapacity = nullptr;
        }
    }
};
SecureBytes_141427F90 sub_00000001414272D0(const Bytes_141427F90* pInput, void* pContext, const unsigned char* pKey, unsigned long long nKeySize);   // 0x00000001414272D0
// iblis: differs it returns a byte vector that wipes itself

struct Key_141427F90
{
    void* p00;                              // 0x00
    unsigned long long nInputSize;          // 0x08
    char pad10[0x30 - 0x10];
    unsigned char* pKeyBegin;               // 0x30
    unsigned char* pKeyEnd;                 // 0x38
};

inline bool Equal_141427F90(const Bytes_141427F90& a, const Bytes_141427F90& b)
{
    const unsigned char* pB = b.pBegin;
    return a.size() == b.size() && memcmp(a.pBegin, pB, a.size()) == 0;
}

// Built without unwind semantics (no eh line): the try block is there, the temporary has no state of its own.
// 0x0000000141427F90
bool sub_0000000141427F90(const Key_141427F90* pKey, const Bytes_141427F90* pExpected, const Bytes_141427F90* pInput, void* pContext)
{
    if (pKey->nInputSize && pInput->size() != pKey->nInputSize)
        return false;
    try
    {
        return Equal_141427F90(*pExpected, sub_00000001414272D0(pInput, pContext, pKey->pKeyBegin, pKey->pKeyEnd - pKey->pKeyBegin));
    }
    catch (...)
    {
        return false;
    }
}
