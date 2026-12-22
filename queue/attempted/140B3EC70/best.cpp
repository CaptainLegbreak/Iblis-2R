extern "C" void _mm_pause(void);
extern "C" __int64 _InterlockedCompareExchange64(__int64 volatile* pTarget, __int64 nExchange, __int64 nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_mm_pause, _InterlockedCompareExchange64, _InterlockedExchangeAdd)

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

// A recursive spin lock: holds its owner's thread id plus one. A thread that already holds it passes straight
// through (and leaves the release to the outer holder); others spin, sleeping a moment every so often.
struct LockGuard_140B3EC70
{
    __int64 volatile* pLock;

    explicit LockGuard_140B3EC70(__int64 volatile* pTarget) : pLock(pTarget)
    {
        __int64 nOwner = (unsigned long long)GetCurrentThreadId() + 1;
        __int64 nPrevious = _InterlockedCompareExchange64(pLock, nOwner, 0);
        if (nPrevious != 0)
        {
            if (nPrevious == nOwner)
            {
                pLock = nullptr;
            }
            else
            {
                int nSpins = 1000;
                while (_InterlockedCompareExchange64(pLock, nOwner, 0) != 0)
                {
                    if (--nSpins <= 0)
                    {
                        Sleep(0);
                        nSpins += 100000;
                    }
                    _mm_pause();
                }
            }
        }
    }
    ~LockGuard_140B3EC70()
    {
        if (pLock)
            *pLock = 0;
    }
};

struct Queue_140B3ED60;
void sub_0000000140B3ED60(Queue_140B3ED60* pQueue, int nFirst, void* pData, int nSecond);   // 0x0000000140B3ED60

class Object_140B3EC70
{
public:
    virtual void Slot0();
    virtual void Destroy();                 // 0x08

    long volatile nRefs;                    // 0x08
    char unk0C[0x2C];
    __int64 volatile nLock;                 // 0x38
    char unk40[0x60];
    char tQueue[0x28];                      // 0xA0
    int nC8;                                // 0xC8

    void AddRef() { _InterlockedExchangeAdd(&nRefs, 1); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy();
    }

    bool Post(int nC8Value, void* pData, int nSecond, int nFirst);
};

// Under the object's lock and holding a reference to it, records the value and queues the entry.
// 0x0000000140B3EC70
bool Object_140B3EC70::Post(int nC8Value, void* pData, int nSecond, int nFirst)
{
    {
        LockGuard_140B3EC70 tGuard(&nLock);
        if (this)
            AddRef();
        nC8 = nC8Value;
        sub_0000000140B3ED60((Queue_140B3ED60*)tQueue, nFirst, pData, nSecond);
    }
    Release();
    return true;
}
