// 0x000000014009A450  the anti-cheat worker singleton: built once (locks, condition, callback), with a notice
// that the anti-cheat is disabled on global regions
#include <emmintrin.h>
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));
struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall InitializeConditionVariable(_RTL_CONDITION_VARIABLE* pCondition);

void sub_0000000140BD1C10(const char*, int, const char*, int, const char*, ...);   // 0x0000000140BD1C10
void sub_00000001415ADDB0();   // 0x00000001415ADDB0
// iblis: differs the worker's exit-time destructor; registered by hand as the image does

struct Queue_14009A450
{
    __m128i a0;
    __m128i a1;
    _RTL_SRWLOCK tLock;

    Queue_14009A450() : a0(_mm_setzero_si128()), a1(_mm_setzero_si128()) { InitializeSRWLock(&tLock); }
};

struct Condition_14009A450
{
    _RTL_CONDITION_VARIABLE tCondition;
    Condition_14009A450() { InitializeConditionVariable(&tCondition); }
};

struct Function_14009A450
{
    unsigned long long nWord;
    unsigned long long aStorage[5];

    Function_14009A450() : nWord(1), aStorage{} {}
};

struct Worker_14009A450
{
    void* pThread;                          // 0x00
    void* volatile pBusy;                   // 0x08
    void* p10;                              // 0x10
    bool bStop;                             // 0x18
    Queue_14009A450 tQueue;                 // 0x20
    Condition_14009A450 tCondition;         // 0x48
    Queue_14009A450 tDone;                  // 0x50
    Function_14009A450 tCallback;           // 0x78

    Worker_14009A450() : pThread(0), pBusy(0), p10(0), bStop(false)
    {
        sub_0000000140BD1C10("ACSDK", 4, "<>", 0, "NetEase Anticheat is disabled on global regions.");
        atexit(sub_00000001415ADDB0);
    }
};

inline Worker_14009A450& GetWorker_14009A450()
{
    static Worker_14009A450 s_tWorker;
    return s_tWorker;
}

// 0x000000014009A450
Worker_14009A450* sub_000000014009A450()
{
    return &GetWorker_14009A450();
}
