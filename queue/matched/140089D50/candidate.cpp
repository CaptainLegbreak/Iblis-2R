#include <new>
// 0x0000000140089D50  the anti-cheat worker singleton: built once (locks, condition, callback), with a notice
// that the anti-cheat is disabled on global regions
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));
struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall InitializeConditionVariable(_RTL_CONDITION_VARIABLE* pCondition);

void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
void sub_000000014151F6C0();   // 0x000000014151F6C0

struct Queue_140089D50
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    _RTL_SRWLOCK tLock;                     // 0x20

    Queue_140089D50() : p00(nullptr), p08(nullptr), p10(nullptr), p18(nullptr) { InitializeSRWLock(&tLock); }
};

struct Condition_140089D50
{
    _RTL_CONDITION_VARIABLE tCondition;
    Condition_140089D50() { InitializeConditionVariable(&tCondition); }
};

struct Function_140089D50
{
    unsigned long long aWords[5];           // 0x00, the first is a tag

    Function_140089D50() : aWords{} { aWords[0] = 1; }
};

struct Worker_140089D50
{
    void* pThread;                          // 0x00
    void* pBusy;                            // 0x08
    void* p10;                              // 0x10
    bool bStop;                             // 0x18
    Queue_140089D50 tQueue;                 // 0x20
    Condition_140089D50 tCondition;         // 0x48
    Queue_140089D50 tDone;                  // 0x50
    Function_140089D50 tCallback;           // 0x78

    Worker_140089D50() : pThread(0), pBusy(0), p10(0), bStop(false)
    {
        sub_0000000140B57020("ACSDK", 4, "<>", 0, "NetEase Anticheat is disabled on global regions.");
        atexit(sub_000000014151F6C0);
    }
};

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler puts the constructor's first stores in the image data, where the original makes them on the first call.
// The footer stands in a namespace here, because under both plain names the compiler takes the block behind the guard for
// one that hardly ever runs and moves it to the end. The object's destructor runs from the function handed to atexit,
// 0x000000014151F6C0, which only stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
// The worker, by its first field, as its recorded destructor declares it. Its address in the image, 0x0000000141E83230, is a
// multiple of 16, and the original depends on it: it zeroes the queues with aligned stores (movdqa).
extern __declspec(align(16)) void* g_0000000141E83230;
extern void* g_0000000141E83230;   // 0x0000000141E83230
extern int g_0000000141E8322C;   // 0x0000000141E8322C

// 0x0000000140089D50
Worker_140089D50* sub_0000000140089D50()
{
    if (g_0000000141E8322C > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141E8322C);
        if (g_0000000141E8322C == -1)
        {
            new (&g_0000000141E83230) Worker_140089D50();
            crt::_Init_thread_footer(&g_0000000141E8322C);
        }
    }
    return reinterpret_cast<Worker_140089D50*>(&g_0000000141E83230);
}
