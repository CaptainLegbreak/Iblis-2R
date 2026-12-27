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

// The device's time values, kept in nanoseconds
struct Time_1409D4040
{
    long long nValue;

    Time_1409D4040(long long n) : nValue(n) {}
    Time_1409D4040(const Time_1409D4040& t) : nValue(t.nValue) {}
    Time_1409D4040 operator-(const Time_1409D4040& t) const { return Time_1409D4040(nValue - t.nValue); }
    bool operator<(const Time_1409D4040& t) const { return nValue < t.nValue; }
};

struct SRWLOCK_1409D43A0 { void* Ptr; };
struct CONDITION_VARIABLE_1409D43A0 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_1409D43A0* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_1409D43A0* pLock);
extern "C" __declspec(dllimport) void __stdcall WakeAllConditionVariable(CONDITION_VARIABLE_1409D43A0* pCondition);

struct Lock_1409D4040
{
    SRWLOCK_1409D43A0* pLock;

    Lock_1409D4040(SRWLOCK_1409D43A0* p) : pLock(p)
    {
        if (pLock)
            AcquireSRWLockExclusive(pLock);
    }
    ~Lock_1409D4040()
    {
        if (pLock)
            ReleaseSRWLockExclusive(pLock);
    }
};

struct Guard_1409D43A0
{
    SRWLOCK_1409D43A0& tLock;
    Guard_1409D43A0(SRWLOCK_1409D43A0& t) : tLock(t) { AcquireSRWLockExclusive(&tLock); }
    ~Guard_1409D43A0() { ReleaseSRWLockExclusive(&tLock); }
};

struct ID3D11Query_1409D4040;

struct Fence_1409D4040
{
    char unk00[8];
    ID3D11Query_1409D4040* pQuery;            // 0x08
    int nState;                         // 0x10
};

struct FenceQueue_1409D4040;

struct FenceIterator_1409D4040
{
    const FenceQueue_1409D4040* pQueue;             // 0x00
    unsigned long long nOffset;         // 0x08

    Fence_1409D4040*& operator*() const;
    FenceIterator_1409D4040& operator++() { ++nOffset; return *this; }
    FenceIterator_1409D4040 operator+(unsigned long long n) const { FenceIterator_1409D4040 t = *this; t.nOffset += n; return t; }
    bool operator!=(const FenceIterator_1409D4040& t) const { return nOffset != t.nOffset; }
};

// A double-ended queue of fences, in blocks of eight
struct FenceQueue_1409D4040
{
    Fence_1409D4040*** ppMap;                 // 0x00
    unsigned long long nMapSize;        // 0x08
    unsigned long long nOffset;         // 0x10
    unsigned long long nSize;           // 0x18

    FenceIterator_1409D4040 begin() const { return { this, nOffset }; }
    FenceIterator_1409D4040 end() const { return { this, nOffset + nSize }; }
    bool empty() const { return nSize == 0; }
    void clear() { nOffset = 0; nSize = 0; }
    FenceIterator_1409D4040 erase(FenceIterator_1409D4040 tFirst, FenceIterator_1409D4040 tLast);   // 0x000000014050FE80
    FenceIterator_1409D4040 erase(FenceIterator_1409D4040 tAt) { return erase(tAt, tAt + 1); }
};

inline Fence_1409D4040*& FenceIterator_1409D4040::operator*() const
{
    return pQueue->ppMap[(nOffset >> 3) & (pQueue->nMapSize - 1)][nOffset & 7];
}

struct ID3D11DeviceContext_1409D4040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual long GetData(ID3D11Query_1409D4040* pQuery, void* pData, unsigned int nSize, unsigned int nFlags);   // 0xE8
};

struct Device_1409D4040
{
    char unk000[0x30];
    SRWLOCK_1409D43A0 tLock;            // 0x030
    char unk038[0x80 - 0x38];
    ID3D11DeviceContext_1409D4040* pContext;  // 0x080
    char unk088[0x4D9 - 0x88];
    bool bLost;                         // 0x4D9
    char unk4DA[0x4E0 - 0x4DA];
    Time_1409D4040 tFlushInterval;            // 0x4E0
    char unk4E8[0x518 - 0x4E8];
    int nWaiting;                       // 0x518
    Time_1409D4040 tLastFlush;                // 0x520
    FenceQueue_1409D4040 tFences;             // 0x528
    SRWLOCK_1409D43A0 tFenceLock;       // 0x548
    CONDITION_VARIABLE_1409D43A0 tFenceCondition;   // 0x550

    Time_1409D4040 UpdateFences(bool bLocked, bool bForce);
};

void sub_00000001409D4430(Device_1409D4040* pDevice, Fence_1409D4040* pFence);   // 0x00000001409D4430

// pm_dx11::Device: asks the context which of the queued fences have passed, and wakes the threads that wait for
// them. A lost device passes them all as failed.
// 0x00000001409D4040
Time_1409D4040 Device_1409D4040::UpdateFences(bool bLocked, bool bForce)
{
    const bool bWait = nWaiting != 0 || bLost;
    if (bWait)
        bForce = true;
    const Time_1409D4040 tElapsed = Time_1409D4040(TIME_GetNanoseconds()) - tLastFlush;
    if (!bForce && tElapsed < tFlushInterval)
        return tElapsed;
    Lock_1409D4040 tGuard(bLocked ? nullptr : &tLock);
    if (!bLost)
    {
        FenceIterator_1409D4040 tFence = tFences.begin();
        while (tFence != tFences.end())
        {
            Fence_1409D4040* pFence = *tFence;
            int nData = 0;
            const long hResult = pContext->GetData(pFence->pQuery, &nData, sizeof(nData), bWait ? 0 : 1);
            if (hResult == 1)
                break;
            sub_00000001409D4430(this, pFence);
            {
                Guard_1409D43A0 tFenceGuard(tFenceLock);
                pFence->nState = hResult >= 0 ? 2 : 3;
            }
            WakeAllConditionVariable(&tFenceCondition);
            tFence = tFences.erase(tFence);
        }
    }
    else
    {
        if (!tFences.empty())
        {
            Guard_1409D43A0 tFenceGuard(tFenceLock);
            for (Fence_1409D4040* pFence : tFences)
                pFence->nState = 3;
            WakeAllConditionVariable(&tFenceCondition);
        }
        tFences.clear();
    }
    tLastFlush = Time_1409D4040(TIME_GetNanoseconds());
    return tFlushInterval;
}
