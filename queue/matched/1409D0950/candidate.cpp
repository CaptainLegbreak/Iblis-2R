// A time value kept in a one-member struct, as a duration or time-point type would be.
template <class T> struct OneMember { T v; };
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
struct SRWLOCK_1409D43A0 { void* Ptr; };
struct CONDITION_VARIABLE_1409D43A0 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_1409D43A0* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_1409D43A0* pLock);
extern "C" __declspec(dllimport) int __stdcall SleepConditionVariableSRW(CONDITION_VARIABLE_1409D43A0* pCondition, SRWLOCK_1409D43A0* pLock, unsigned long nMilliseconds, unsigned long nFlags);

struct Guard_1409D43A0
{
    SRWLOCK_1409D43A0& tLock;
    Guard_1409D43A0(SRWLOCK_1409D43A0& t) : tLock(t) { AcquireSRWLockExclusive(&tLock); }
    ~Guard_1409D43A0() { ReleaseSRWLockExclusive(&tLock); }
};

struct Payload_1409D3A10
{
    void* aData[11] = {};
};

struct CpuFence_1409D0950
{
    long nId;                           // 0x00
    void* pQuery;                       // 0x08
    int nState;                         // 0x10 (1: submitted, 2: done)
};

struct Device_1409D0950
{
    char unk000[0x30];
    SRWLOCK_1409D43A0 tContextLock;     // 0x030
    char unk038[0x4D8 - 0x38];
    bool bThreaded;                     // 0x4D8
    char unk4D9[0x548 - 0x4D9];
    SRWLOCK_1409D43A0 tLock;            // 0x548
    CONDITION_VARIABLE_1409D43A0 tCondition;   // 0x550

    bool WaitForFence(CpuFence_1409D0950* pFence, OneMember<long long> tTimeout);
};

// The device as these two see it
struct Queue_1409D3A10;
struct Renderer_1409D4AC0;
void sub_00000001409D3A10(Queue_1409D3A10* pQueue, unsigned char nType, int nValue, void* pContext, const Payload_1409D3A10& tPayload);   // 0x00000001409D3A10
long sub_00000001409D4AC0(Renderer_1409D4AC0* pThis, void* pAsync, void* pData, unsigned int nDataSize, OneMember<long long> nTimeout);   // 0x00000001409D4AC0
void sub_00000001409D4430(Device_1409D0950* pDevice, CpuFence_1409D0950* pFence);   // 0x00000001409D4430

struct Time_1409D0950
{
    unsigned long long v;

    OneMember<long long> operator-(const Time_1409D0950& t) const { return { (long long)(v - t.v) }; }
};
inline Time_1409D0950 GetTime_1409D0950()
{
    return { TIME_GetNanoseconds() };
}

inline void PostEvent_1409D0950(Device_1409D0950* pDevice, unsigned char nType)
{
    sub_00000001409D3A10((Queue_1409D3A10*)pDevice, nType, 0, nullptr, Payload_1409D3A10());
}

inline bool TryWait_1409D0950(CONDITION_VARIABLE_1409D43A0* pCondition, SRWLOCK_1409D43A0* pLock, long long nTimeout)
{
    const long long nMilliseconds = nTimeout / 1000000;
    unsigned long nWait = (unsigned long)nMilliseconds;
    if (nWait != nMilliseconds)
        nWait = 0xFFFFFFFF;
    return SleepConditionVariableSRW(pCondition, pLock, nWait, 0) != 0;
}

// Waits until the graphics card has passed a fence. With a thread of its own for the commands the state of the fence
// is waited for, otherwise the query behind it is polled here. Returns false when the time ran out.
// 0x00000001409D0950
bool Device_1409D0950::WaitForFence(CpuFence_1409D0950* pFence, OneMember<long long> tTimeout)
{
    if (bThreaded)
    {
        if (pFence->nState == 1)
        {
            PostEvent_1409D0950(this, 4);
            const Time_1409D0950 tStart = GetTime_1409D0950();
            Time_1409D0950 tNow = tStart;
            Guard_1409D43A0 tGuard(tLock);
            while (pFence->nState == 1 && (tNow - tStart).v < tTimeout.v)
            {
                TryWait_1409D0950(&tCondition, &tLock, tTimeout.v - (tNow - tStart).v);
                tNow = GetTime_1409D0950();
            }
            PostEvent_1409D0950(this, 5);
            return pFence->nState == 2;
        }
    }
    else
    {
        Guard_1409D43A0 tGuard(tContextLock);
        int nData = 0;
        if (sub_00000001409D4AC0((Renderer_1409D4AC0*)this, pFence->pQuery, &nData, sizeof(nData), tTimeout))
        {
            return false;
        }
        sub_00000001409D4430(this, pFence);
    }
    return true;
}
