// iblis: eh:sc
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);

struct Ec { Ec(const Ec&) {} };
struct Storage_140B19AA0
{
    char pad0x000[0x178];
    void* pLock;                            // 0x178
};
extern Storage_140B19AA0* g_0000000141E53618;   // 0x0000000141E53618

// Holds the storage's exclusive lock for its lifetime.
struct LockGuard_140B19AA0
{
    void** pLock;

    LockGuard_140B19AA0(void** p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140B19AA0() { ReleaseSRWLockExclusive(pLock); }   // 0x0000000140B1AC30
};

struct Key_140B19AA0
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08

    Key_140B19AA0(const Key_140B19AA0& tOther) : p0(tOther.p0), p8(tOther.p8) {}
};
void* sub_0000000140B1A620(Key_140B19AA0 tKey, unsigned char nKind, int nValue, void* pArg, bool bFlag, int nUnused,
                           void* pExtra, LockGuard_140B19AA0* pGuard);   // 0x0000000140B1A620

// Runs 0x140B1A620 on a copy of the key under the storage's exclusive lock.
// 0x0000000140B19AA0
void* sub_0000000140B19AA0(Key_140B19AA0* pKey, unsigned char nKind, int nValue, Ec pArg)
{
    LockGuard_140B19AA0 tGuard(&g_0000000141E53618->pLock);
    return sub_0000000140B1A620(*pKey, nKind, nValue, nullptr, false, 0, nullptr, &tGuard);
}
