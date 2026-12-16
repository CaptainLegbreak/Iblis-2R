struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct Lock_0000000140C81DF0
{
    Lock_0000000140C81DF0() { InitializeSRWLock(&tLock); }
    _RTL_SRWLOCK tLock;
};

// A deque (map, map size, offset, size); its destructor is shared with other units.
struct Queue_0000000140C81DF0
{
    Queue_0000000140C81DF0() : pMap(0), nMapSize(0), nOffset(0), nSize(0) {}
    ~Queue_0000000140C81DF0();   // 0x000000014009A5F0
    // iblis: differs the shared deque destructor, declared there as a free function taking the deque
    void** pMap;
    unsigned long long nMapSize;
    unsigned long long nOffset;
    unsigned long long nSize;
};

struct LockedQueue_0000000140C81DF0
{
    Lock_0000000140C81DF0 tLock;
    Queue_0000000140C81DF0 tQueue;
};

// Returns the locked queue, built on first use.
// 0x0000000140C81DF0
LockedQueue_0000000140C81DF0* sub_0000000140C81DF0()
{
    static LockedQueue_0000000140C81DF0 s_tQueue;
    return &s_tQueue;
}
