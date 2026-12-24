// Checks a tag: rejects input of the wrong length for the key's scheme, computes the tag of the input with the
// key (0x1414272D0) and compares it with the expected one; the computed copy is wiped before it is freed.
#include <intrin.h>
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)
extern "C" void free(void* pMemory);   // 0x00000001414E8158
// iblis: differs the block is passed here

struct Bytes_141427590
{
    unsigned char* pBegin;                  // 0x00
    unsigned char* pEnd;                    // 0x08
    unsigned char* pCapacity;               // 0x10

    unsigned long long size() const { return pEnd - pBegin; }
};
struct SecureBytes_141427590 : Bytes_141427590
{
    ~SecureBytes_141427590()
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
SecureBytes_141427590 sub_00000001414272D0(const Bytes_141427590* pInput, void* pContext, const unsigned char* pKey, unsigned long long nKeySize);   // 0x00000001414272D0
// iblis: differs it returns a byte vector that wipes itself

struct Scheme_141427590
{
    virtual unsigned long long GetInputSize();
};
struct Key_141427590
{
    void* p00;                              // 0x00
    Scheme_141427590* pScheme;              // 0x08
    unsigned char* pKeyBegin;               // 0x10
    unsigned char* pKeyEnd;                 // 0x18
};

inline bool Equal_141427590(const Bytes_141427590& a, const Bytes_141427590& b)
{
    const unsigned char* pB = b.pBegin;
    return a.size() == b.size() && memcmp(a.pBegin, pB, a.size()) == 0;
}

// Built without unwind semantics (no eh line): the try block is there, the temporary has no state of its own.
// 0x0000000141427590
bool sub_0000000141427590(const Key_141427590* pKey, const Bytes_141427590* pExpected, const Bytes_141427590* pInput, void* pContext)
{
    Scheme_141427590* pScheme = pKey->pScheme;
    if (pInput->size() != pScheme->GetInputSize())
        return false;
    try
    {
        return Equal_141427590(*pExpected, sub_00000001414272D0(pInput, pContext, pKey->pKeyBegin, pKey->pKeyEnd - pKey->pKeyBegin));
    }
    catch (...)
    {
        return false;
    }
}
