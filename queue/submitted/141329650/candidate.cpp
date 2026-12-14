// Returns the function-local static lock, initialising its critical section on first use (thread-safe static);
// its destructor deletes the critical section at exit.
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Lock_141329650
{
    CRITICAL_SECTION tSection;

    Lock_141329650() { InitializeCriticalSection(&tSection); }
    ~Lock_141329650() { DeleteCriticalSection(&tSection); }
};

// 0x0000000141329650
Lock_141329650* sub_0000000141329650()
{
    static Lock_141329650 s_tLock;   // 0x0000000142621FF8
    return &s_tLock;
}
