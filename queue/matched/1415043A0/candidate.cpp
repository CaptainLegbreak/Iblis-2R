#include <intrin.h>

class RefCount_1415043A0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

template <class T>
struct SharedPtr_1415043A0
{
    T* p;
    RefCount_1415043A0* pRefCount;

    SharedPtr_1415043A0(SharedPtr_1415043A0&& tOther) : p(tOther.p), pRefCount(tOther.pRefCount)
    {
        tOther.p = nullptr;
        tOther.pRefCount = nullptr;
    }
    ~SharedPtr_1415043A0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_1415043A0* pCount = pRefCount;
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
    explicit operator bool() const { return p != nullptr; }
    T* operator->() const { return p; }
};

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct Thread_1415043A0
{
    void* hThread;                      // 0x00
};

struct LockGuard_1415043A0
{
    _RTL_SRWLOCK* pLock;
    explicit LockGuard_1415043A0(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_1415043A0() { ReleaseSRWLockExclusive(pLock); }
    long long aRest[1];                    // the size is inferred from the frame
};

struct Worker_1415043A0
{
    char _unk0x00[0x20];
    SharedPtr_1415043A0<Thread_1415043A0> pThread;   // 0x20
    _RTL_SRWLOCK tLock;                          // 0x30
    bool bRunning;                               // 0x38

    bool Stop();
};

// Takes the worker's thread, tells it to stop, waits for it and closes its handle; false when none was running.
// 0x00000001415043A0
bool Worker_1415043A0::Stop()
{
    LockGuard_1415043A0 tGuard(&tLock);
    SharedPtr_1415043A0<Thread_1415043A0> pOld(static_cast<SharedPtr_1415043A0<Thread_1415043A0>&&>(pThread));
    if (!pOld)
        return false;
    bRunning = false;
    WaitForSingleObject(pOld->hThread, 0xFFFFFFFF);
    CloseHandle(pOld->hThread);
    pOld->hThread = nullptr;
    return true;
}
