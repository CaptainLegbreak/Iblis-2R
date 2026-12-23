#include <atomic>
#include <intrin.h>
extern "C" void _mm_pause(void);
#pragma intrinsic(_mm_pause, _InterlockedCompareExchange64, _InterlockedExchangeAdd)

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

// Takes a lock if it is free.
inline bool TryAcquire(__int64 volatile* pLock, __int64 nOwner)
{
    if (_InterlockedCompareExchange64(pLock, nOwner, 0) == 0)
        return true;
    return false;
}

// A recursive spin lock: holds its owner's thread id plus one. A thread that already holds it passes straight
// through (and leaves the release to the outer holder); others spin, sleeping a moment every so often.
struct LockGuard_140B3EC70
{
    __int64 volatile* pLock;

    explicit LockGuard_140B3EC70(__int64 volatile* pTarget) : pLock(Acquire(pTarget)) {}
    static __int64 volatile* Acquire(__int64 volatile* pLock)
    {
        __int64 nOwner = (unsigned long long)GetCurrentThreadId() + 1;
        __int64 nPrevious = _InterlockedCompareExchange64(pLock, nOwner, 0);
        if (nPrevious != 0)
        {
            if (nPrevious == nOwner)
                return nullptr;
            int nSpins = 1000;
            while (!TryAcquire(pLock, nOwner))
            {
                if (--nSpins <= 0)
                {
                    Sleep(0);
                    nSpins += 100000;
                }
                _mm_pause();
            }
        }
        return pLock;
    }
    ~LockGuard_140B3EC70()
    {
        if (pLock)
            *pLock = 0;
    }
};

struct Array_1400E4190;
char* sub_0000000140B3ED60(Array_1400E4190* pBuffer, unsigned int nOffset, const void* pSource, unsigned int nLength);   // 0x0000000140B3ED60

class Object_140B3EC70
{
public:
    virtual void Slot0();
    virtual void Destroy();                 // 0x08

    std::atomic<int> nRefs;                 // 0x08
    char unk0C[0x2C];
    __int64 volatile nLock;                 // 0x38
    char unk40[0x60];
    char tBuffer[0x28];                     // 0xA0
    int nC8;                                // 0xC8

    void AddRef() { _InterlockedExchangeAdd((long volatile*)&nRefs, 1); }
    void Release()
    {
        if (nRefs-- == 1)
            Destroy();
    }

    bool Post(int nC8Value, void* pData, unsigned int nSecond, unsigned int nFirst);
};

// Under the object's lock and holding a reference to it, records the value and adds the entry to the buffer.
// 0x0000000140B3EC70
bool Object_140B3EC70::Post(int nC8Value, void* pData, unsigned int nSecond, unsigned int nFirst)
{
    void* pCopy = pData;       // non-original: a copy read through a reference keeps the register order
    void*& pEntry = pCopy;
    {
        LockGuard_140B3EC70 tGuard(&nLock);
        if (this)
            AddRef();
        nC8 = nC8Value;
        sub_0000000140B3ED60((Array_1400E4190*)tBuffer, nFirst, pEntry, nSecond);
    }
    Release();
    return true;
}
