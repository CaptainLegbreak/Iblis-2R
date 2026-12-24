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

struct Lock_1412A3080
{
    CRITICAL_SECTION tSection;

    Lock_1412A3080() { InitializeCriticalSection(&tSection); }
    ~Lock_1412A3080() { DeleteCriticalSection(&tSection); }
};

// 0x00000001412A3080
Lock_1412A3080* sub_00000001412A3080()
{
    static Lock_1412A3080 s_tLock;   // 0x0000000142532498
    return &s_tLock;
}
