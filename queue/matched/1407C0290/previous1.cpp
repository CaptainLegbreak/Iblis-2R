// Stops the worker thread when it runs: signals it (0x1407D04B0 and the stop flag), waits for it and closes its
// handle, then under the queue lock empties the job queue and its count, and marks the worker stopped.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

#include <emmintrin.h>
struct Entry_1407D19D0;
// The job queue: a deque of 0x38-byte entries in 8-entry blocks.
struct QueueData_1407C0290
{
    Entry_1407D19D0** ppMap;                // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18
};
struct Queue_1407C0290 : QueueData_1407C0290
{
    // non-original: intrinsics, each half zeroed through its own integer register as in the original
    Queue_1407C0290()
    {
        const __m128i a = _mm_setzero_si128();
        const __m128i b = _mm_set1_epi32(0);
        _mm_storeu_si128((__m128i*)this, a);
        _mm_storeu_si128((__m128i*)this + 1, b);
    }
    ~Queue_1407C0290() { Tidy(); }
    void Tidy();   // 0x00000001407D17B0
    Queue_1407C0290& operator=(Queue_1407C0290&& tOther)
    {
        Tidy();
        static_cast<QueueData_1407C0290&>(*this) = tOther;
        return *this;
    }
};
extern Queue_1407C0290 g_0000000141E2A190;   // 0x0000000141E2A190
// iblis: differs the queue is the whole deque here (its map pointer first), where 0x1407D19D0 names only the map
extern char g_0000000141E2A1B0[];   // 0x0000000141E2A1B0
extern int g_0000000141EF87C4;   // 0x0000000141EF87C4
extern bool g_0000000141EF9E2C;   // 0x0000000141EF9E2C
extern int g_0000000141EF9B1C;   // 0x0000000141EF9B1C
extern void* g_0000000141EFA9F8;   // 0x0000000141EFA9F8
void sub_00000001407D04B0();   // 0x00000001407D04B0

// 0x00000001407C0290
void sub_00000001407C0290()
{
    if (!g_0000000141EF87C4)
        return;
    sub_00000001407D04B0();
    g_0000000141EF9E2C = true;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    WaitForSingleObject(g_0000000141EFA9F8, 0xFFFFFFFF);
    CloseHandle(g_0000000141EFA9F8);
    g_0000000141EFA9F8 = nullptr;
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141E2A1B0);
    g_0000000141E2A190 = Queue_1407C0290();
    g_0000000141EF9B1C = 0;
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141E2A1B0);
    g_0000000141EF87C4 = 0;
}
