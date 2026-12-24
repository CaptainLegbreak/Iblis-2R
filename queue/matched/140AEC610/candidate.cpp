struct SRWLOCK_140AEC610 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_140AEC610* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_140AEC610* pLock);

// A nine-byte key.
struct Key_140AEC610
{
    unsigned char aBytes[9];
};

struct Table_140AEC610
{
    char pad000[0x948];
    SRWLOCK_140AEC610 aLocks[16];       // 0x948
};

struct Owner_140AEC530;
int sub_0000000140AEC530(Owner_140AEC530* pTable, unsigned const char* pKey, unsigned char nKind, void* pArg);   // 0x0000000140AEC530

// Runs 0x140AEC530 under the lock of the key's stripe: the key's bytes folded to four bits, offset by the kind.
// 0x0000000140AEC610
int sub_0000000140AEC610(Table_140AEC610* pThis, const Key_140AEC610* pKey, unsigned char nKind, void* pArg)
{
    Key_140AEC610 tKey = *pKey;
    unsigned int nHash_ = 0; unsigned int& nHash = nHash_;
    for (int i = 8; i >= 0; --i)
        nHash = tKey.aBytes[i] ^ nHash;
    SRWLOCK_140AEC610* pLock = &pThis->aLocks[((nHash >> 4) ^ nHash) + nKind & 0xF];
    struct G { SRWLOCK_140AEC610* p; G(SRWLOCK_140AEC610* q) : p(q) { AcquireSRWLockExclusive(p); } ~G() { ReleaseSRWLockExclusive(p); } } g(pLock);
    return sub_0000000140AEC530((Owner_140AEC530*)pThis, (unsigned const char*)&tKey, nKind, pArg);
}
