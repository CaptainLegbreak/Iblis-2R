// iblis: eh:sc
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);

struct Storage_140B19B40
{
    char pad0x000[0x178];
    void* pLock;                            // 0x178
};
extern Storage_140B19B40* g_0000000141E53618;   // 0x0000000141E53618

// Holds the storage's exclusive lock for its lifetime.
struct LockGuard_140B19B40
{
    void** pLock;

    LockGuard_140B19B40(void** p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140B19B40() { ReleaseSRWLockExclusive(pLock); }   // 0x0000000140B1AC30
};

struct Key_140B19B40
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08

    Key_140B19B40(const Key_140B19B40& tOther) : p0(tOther.p0), p8(tOther.p8) {}
};

void* sub_0000000140B1A620(Key_140B19B40 tKey, unsigned char nKind, int nValue, void* pArg, bool bFlag, int nUnused,
                           void* pExtra, LockGuard_140B19B40* pGuard);   // 0x0000000140B1A620

// Runs 0x140B1A620 on a copy of the key, for every kind, under the storage's exclusive lock.
// 0x0000000140B19B40
void* sub_0000000140B19B40(Key_140B19B40* pKey)
{
    LockGuard_140B19B40 tGuard(&g_0000000141E53618->pLock);
    return sub_0000000140B1A620(*pKey, 0xFF, 5000, nullptr, true, 0, nullptr, &tGuard);
}
