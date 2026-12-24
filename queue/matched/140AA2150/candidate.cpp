// iblis: std:c++17
// iblis: eh:sc
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_140AA2150_Owner
{
    char pad0[0x1400];
    _RTL_SRWLOCK tLock;
};

sub_140AA2150_Owner* sub_0000000140AA5090();   // 0x0000000140AA5090
// iblis: differs this unit's own view of the types; same registers and sizes
extern char g_0000000141C43E70[];   // 0x0000000141C43E70

struct sub_140AA2150_Guard
{
    void* pUnk0;

    sub_140AA2150_Guard() noexcept;
};

// 0x0000000140AA2150
sub_140AA2150_Guard::sub_140AA2150_Guard() noexcept
{
    AcquireSRWLockExclusive(&sub_0000000140AA5090()->tLock);
    pUnk0 = g_0000000141C43E70;
}
