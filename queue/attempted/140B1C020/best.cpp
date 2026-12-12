struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_140B1C020_Owner
{
    char pad0[0x1400];
    _RTL_SRWLOCK tLock;
};

sub_140B1C020_Owner* sub_0000000140B1EF60();   // 0x0000000140B1EF60
extern char g_0000000141D33090[];   // 0x0000000141D33090

struct sub_140B1C020_Guard
{
    void* pUnk0;

    sub_140B1C020_Guard();
};

// 0x0000000140B1C020
sub_140B1C020_Guard::sub_140B1C020_Guard()
{
    AcquireSRWLockExclusive(&sub_0000000140B1EF60()->tLock);
    pUnk0 = g_0000000141D33090;
}
