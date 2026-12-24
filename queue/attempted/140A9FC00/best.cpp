// iblis: eh:sc
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);

struct Ec { Ec(const Ec&) {} };
struct Storage_140A9FC00
{
    char pad0x000[0x178];
    void* pLock;                            // 0x178
};
extern Storage_140A9FC00* g_0000000141D64398;   // 0x0000000141D64398

// Holds the storage's exclusive lock for its lifetime.
struct LockGuard_140A9FC00
{
    void** pLock;

    LockGuard_140A9FC00(void** p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140A9FC00() { ReleaseSRWLockExclusive(pLock); }   // 0x0000000140AA0D60
};

struct Key_140A9FC00
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08

    Key_140A9FC00(const Key_140A9FC00& tOther) : p0(tOther.p0), p8(tOther.p8) {}
};
void* sub_0000000140AA0750(Key_140A9FC00 tKey, unsigned char nKind, int nValue, void* pArg, bool bFlag, int nUnused,
                           void* pExtra, LockGuard_140A9FC00* pGuard);   // 0x0000000140AA0750

// Runs 0x140AA0750 on a copy of the key under the storage's exclusive lock.
// 0x0000000140A9FC00
void* sub_0000000140A9FC00(Key_140A9FC00* pKey, unsigned char nKind, int nValue, Ec pArg)
{
    LockGuard_140A9FC00 tGuard(&g_0000000141D64398->pLock);
    return sub_0000000140AA0750(*pKey, nKind, nValue, nullptr, false, 0, nullptr, &tGuard);
}
