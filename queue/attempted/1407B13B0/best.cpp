extern "C" char _InterlockedExchange8(char volatile* pTarget, char cValue);
#pragma intrinsic(_InterlockedExchange8)
#include <new>
#include <string.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;                      // 0x00
};
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}

struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* pCriticalSection);
extern "C" __declspec(dllimport) void* __stdcall CreateEventW(void* pSecurity, int bManualReset, int bInitialState, const wchar_t* szName);
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreExW(void* lpSemaphoreAttributes, long lInitialCount, long lMaximumCount,
    const wchar_t* lpName, unsigned long dwFlags, unsigned long dwDesiredAccess);
bool sub_0000000140B52C50(void* pUnused, ...);   // 0x0000000140B52C50
// iblis: differs the caller tests the result of the tail-called report function
bool sub_0000000140B53590(bool* pHandled);   // 0x0000000140B53590
void sub_0000000140B55910();   // 0x0000000140B55910
// iblis: differs the fatal error handler never returns, so the caller ends in int3

inline void Stop() { sub_0000000140B55910(); __debugbreak(); }
inline void Stop2() { sub_0000000140B55910(); __assume(0); }
[[noreturn]] inline void Stop3() { sub_0000000140B55910(); __debugbreak(); }
inline void End() { sub_0000000140B55910();  }
[[noreturn]] inline void Fail(bool b) { if (b) __debugbreak(); sub_0000000140B55910(); __assume(0); }
inline void FailEvent()
{
    char cUnused;
    if (sub_0000000140B52C50(&cUnused))
        __debugbreak();
    sub_0000000140B55910();
}
inline void FailSemaphore()
{
    bool bHandled;
    if (sub_0000000140B53590(&bHandled))
        __debugbreak();
    sub_0000000140B55910();
}
struct Array_1407B13B0
{
    void* pData = nullptr;                  // 0x00
    unsigned long long nSize = 0;           // 0x08
    unsigned long long nCapacity = 0;       // 0x10
};
struct Event_1407B13B0
{
    void* hEvent;                           // 0x00

    Event_1407B13B0(bool bManualReset, bool bSet)
    {
        hEvent = CreateEventW(nullptr, bManualReset, bSet, nullptr);
        if (!hEvent)
        {
            char cUnused;
            if (sub_0000000140B52C50(&cUnused)) __debugbreak(); End();
        }
    }
};
struct Semaphore_1407B13B0
{
    void* hSemaphore;                       // 0x00

    Semaphore_1407B13B0(long nCount)
    {
        hSemaphore = CreateSemaphoreExW(nullptr, nCount, 0x7FFFFFFF, nullptr, 0, 0x1F0003);
        if (!hSemaphore)
        {
            bool bHandled;
            Fail(sub_0000000140B53590(&bHandled));
        }
    }
};
struct Lock_1407B13B0
{
    _RTL_CRITICAL_SECTION t;                // 0x00

    Lock_1407B13B0() { InitializeCriticalSection(&t); }
};
struct D2Object1407B1390Strc
{
    char aUnk0x00[0x38];                    // 0x00

    D2Object1407B1390Strc();   // 0x00000001407B1390
};
// The empty tree: its header points at itself.
struct Tree_1407B13B0
{
    void* pRoot;                            // 0x00
    void* pFirst;                           // 0x08
    void* pLast;                            // 0x10
    bool bColor;                            // 0x18

    Tree_1407B13B0()
    {
        pRoot = nullptr;
        pFirst = this;
        pLast = this;
        bColor = false;
    }
};
struct Map_1407B13B0 : Tree_1407B13B0
{
    unsigned long long nSize;               // 0x20

    Map_1407B13B0() { nSize = 0; }
};
struct List_1407B13B0
{
    void* pNext;                            // 0x00
    void* pPrevious;                        // 0x08

    List_1407B13B0() { pPrevious = this; pNext = this; }
};
struct Pool_1407B13B0;
struct PoolPart_1407B13B0
{
    Pool_1407B13B0* pPool;                  // 0x00
    int nBlock;                             // 0x08
    unsigned char nPart;                    // 0x0C
    Tree_1407B13B0 tBlocks;                 // 0x10
    void* pBlocks;                          // 0x30

    PoolPart_1407B13B0(Pool_1407B13B0* p, int n, unsigned char nIndex) : pPool(p), nBlock(n), nPart(nIndex) { pBlocks = nullptr; }
};
struct Pool_1407B13B0
{
    void* p00 = nullptr;                    // 0x00
    const char* szName = nullptr;           // 0x08
    void* p10 = nullptr;                    // 0x10
    union
    {
        void* p18 = nullptr;                // 0x18
        int nBlock;
    };
    void* p20 = nullptr;                    // 0x20
    unsigned short nAlign = 0;              // 0x28
    unsigned char bFixed = 0;               // 0x2A
    Lock_1407B13B0 tLock;                   // 0x30
    PoolPart_1407B13B0* apParts[1] = {};    // 0x58

    void Init(const char* sz, int n, unsigned short nTo, unsigned char b)
    {
        szName = sz;
        nBlock = n;
        nAlign = nTo;
        bFixed = b;
        for (unsigned char i = 0; i < 1; ++i)
        {
            void* p = GetAllocator()->Alloc(sizeof(PoolPart_1407B13B0), 0x10);
            apParts[i] = p ? new (p) PoolPart_1407B13B0(this, 24, i + 1) : nullptr;
        }
    }
};
struct Object_1407B23B0
{
    char aUnk0x000[0x158];                  // 0x000

    Object_1407B23B0();   // 0x00000001407B23B0
};
struct EventQueue_1407B13B0
{
    Array_1407B13B0 tArray;                 // 0x000
    Event_1407B13B0 tEvent;                 // 0x018
    char bStopped;                          // 0x020
    int nKind;                              // 0x024
    D2Object1407B1390Strc aSlots[32];       // 0x028
    Lock_1407B13B0 tLock;                   // 0x728
    Map_1407B13B0 tByKey;                   // 0x750
    Semaphore_1407B13B0 tSemaphore;         // 0x778
    List_1407B13B0 tWaiting;                // 0x780
    Pool_1407B13B0 tPool;                   // 0x790
    Object_1407B23B0 tStatistics;           // 0x7F0
    void* pOwner;                           // 0x948

    EventQueue_1407B13B0(int n, void* p);
};

// Makes an event queue: its lock, event and semaphore, 32 empty slots and the pool that events come from.
// 0x00000001407B13B0
EventQueue_1407B13B0::EventQueue_1407B13B0(int n, void* p) : tEvent(true, false), tSemaphore(0)
{
    nKind = n;
    _InterlockedExchange8(&bStopped, 0);
    pOwner = nullptr;
    tPool.Init("Event Pool", 0x1800, 32, 0);
}
