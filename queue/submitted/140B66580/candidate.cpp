struct SRWLOCK_140B66580 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_140B66580* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_140B66580* pLock);

// A nine-byte key.
struct Key_140B66580
{
    unsigned char aBytes[9];
};

struct Table_140B66580
{
    char pad000[0x948];
    SRWLOCK_140B66580 aLocks[16];       // 0x948
};

struct Owner_140B664A0;
int sub_0000000140B664A0(Owner_140B664A0* pTable, unsigned const char* pKey, unsigned char nKind, void* pArg);   // 0x0000000140B664A0

// Runs 0x140B664A0 under the lock of the key's stripe: the key's bytes folded to four bits, offset by the kind.
// 0x0000000140B66580
int sub_0000000140B66580(Table_140B66580* pThis, const Key_140B66580* pKey, unsigned char nKind, void* pArg)
{
    Key_140B66580 tKey = *pKey;
    unsigned int nHash_ = 0; unsigned int& nHash = nHash_;
    for (int i = 8; i >= 0; --i)
        nHash = tKey.aBytes[i] ^ nHash;
    SRWLOCK_140B66580* pLock = &pThis->aLocks[((nHash >> 4) ^ nHash) + nKind & 0xF];
    struct G { SRWLOCK_140B66580* p; G(SRWLOCK_140B66580* q) : p(q) { AcquireSRWLockExclusive(p); } ~G() { ReleaseSRWLockExclusive(p); } } g(pLock);
    return sub_0000000140B664A0((Owner_140B664A0*)pThis, (unsigned const char*)&tKey, nKind, pArg);
}
