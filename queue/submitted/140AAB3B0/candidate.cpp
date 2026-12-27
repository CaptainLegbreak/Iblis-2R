#include <malloc.h>
#include <string.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct HashContext_140AB2630
{
    unsigned long long nBits;               // 0x00
    unsigned int aState[5];                 // 0x08
    unsigned char aBlock[64];               // 0x1C
};
void sub_0000000140AB2720(HashContext_140AB2630* pContext, unsigned char* pDigest);   // 0x0000000140AB2720

struct Words_140AB16F0
{
    void AppendBytes(const unsigned char* pBytes, unsigned int nCount);   // 0x0000000140AB16F0
};

// A large number, kept on the heap.
struct Number_140AAB3B0
{
    Number_140AAB3B0();   // 0x0000000140AAB070
    // iblis: differs a constructor
    ~Number_140AAB3B0();   // 0x0000000140AAB150
    // iblis: differs a destructor

    Words_140AB16F0* pWords;                // 0x00
};
struct Rsa_140AAB3B0
{
    Number_140AAB3B0 tModulus;              // 0x00
    Number_140AAB3B0 tExponent;             // 0x08

    void SetKey(const unsigned char* pModulus, unsigned int nModulus, const unsigned char* pExponent, unsigned int nExponent)
    {
        tModulus.pWords->AppendBytes(pModulus, nModulus);
        tExponent.pWords->AppendBytes(pExponent, nExponent);
    }
    void Process(unsigned char* pData, unsigned int nSize);   // 0x0000000140AB1D10
};

// A signature check under way: the archive's last bytes are the signature and are held back from the hash.
struct SignatureToken_140AAB3B0
{
    unsigned int nModulus;                  // 0x00
    unsigned int nExponent;                 // 0x04
    int nHeld;                              // 0x08
    int nReserve;                           // 0x0C
    unsigned char* pHeld;                   // 0x10
    HashContext_140AB2630 tHash;            // 0x18
};

// Ends a signature check and frees its token: true when the held-back block starts with 'SIGN' and, decrypted with the
// public key, is the padded digest of what was hashed.
// 0x0000000140AAB3B0
int sub_0000000140AAB3B0(SignatureToken_140AAB3B0* pToken, const unsigned char* pModulus, const unsigned char* pExponent)
{
    int bValid = 0;
    if (pToken->nHeld == pToken->nReserve && *(const unsigned int*)pToken->pHeld == 0x5349474E)
    {
        unsigned char* const pExpected = (unsigned char*)_alloca(pToken->nModulus);
        memset(pExpected, 0xBB, pToken->nModulus);
        pExpected[pToken->nModulus - 1] = 0x0B;
        sub_0000000140AB2720(&pToken->tHash, pExpected);
        unsigned char* const pSignature = (unsigned char*)_alloca(pToken->nModulus);
        memcpy(pSignature, pToken->pHeld + 4, pToken->nModulus);
        Rsa_140AAB3B0 tRsa;
        tRsa.SetKey(pModulus, pToken->nModulus, pExponent, pToken->nExponent);
        tRsa.Process(pSignature, pToken->nModulus);
        bValid = memcmp(pSignature, pExpected, pToken->nModulus) == 0;
    }
    sub_0000000140B3AC60()->Free(pToken->pHeld);
    GetAllocator()->Free(pToken);
    return bValid;
}
