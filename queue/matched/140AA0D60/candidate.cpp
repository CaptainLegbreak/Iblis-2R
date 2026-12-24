// iblis: eh:sc
// Unlocks the lock a guard holds.
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);
struct Guard_140AA0D60
{
    void* pLock;                            // 0x00

    ~Guard_140AA0D60();
};

// 0x0000000140AA0D60
Guard_140AA0D60::~Guard_140AA0D60()
{
    ReleaseSRWLockExclusive(pLock);
}
