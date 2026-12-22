// iblis: eh:sc
// Unlocks the lock a guard holds.
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);
struct Guard_140B1AC30
{
    void* pLock;                            // 0x00

    ~Guard_140B1AC30();
};

// 0x0000000140B1AC30
Guard_140B1AC30::~Guard_140B1AC30()
{
    ReleaseSRWLockExclusive(pLock);
}
