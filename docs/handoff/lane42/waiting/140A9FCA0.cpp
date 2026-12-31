// iblis: eh:sc
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);

struct Storage_14075E9C0
{
    char pad0x000[0x178];
    void* pLock;                            // 0x178
};
extern Storage_14075E9C0* g_0000000141D64398;   // 0x0000000141D64398

// Holds the storage's exclusive lock for its lifetime.
struct LockGuard_140A9FCA0
{
    void** pLock;

    LockGuard_140A9FCA0(void** p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140A9FCA0() { ReleaseSRWLockExclusive(pLock); }   // 0x0000000140AA0D60
};

struct Key_140A9FCA0
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08

    Key_140A9FCA0(const Key_140A9FCA0& tOther) : p0(tOther.p0), p8(tOther.p8) {}
};

void* sub_0000000140AA0750(Key_140A9FCA0 tKey, unsigned char nKind, int nValue, bool bUnused, bool bFlag, int nUnused,
                           void* pExtra, LockGuard_140A9FCA0* pGuard);   // 0x0000000140AA0750

// The key, handed over as one pointer by value.
struct KeyRef_140A9FCA0
{
    Key_140A9FCA0* p;                       // 0x00
};

// Runs 0x140AA0750 on a copy of the key, for every kind, under the storage's exclusive lock.
// 0x0000000140A9FCA0
void* sub_0000000140A9FCA0(KeyRef_140A9FCA0 tKey)
{
    LockGuard_140A9FCA0 tGuard(&g_0000000141D64398->pLock);
    return sub_0000000140AA0750(*tKey.p, 0xFF, 5000, false, true, 0, nullptr, &tGuard);
}
