// iblis: std:c++17
struct FileTime
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};
struct D2FileTimeStrc;
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40
// A time in nanoseconds since 1970.
struct Nanoseconds
{
    long long n;
};
__forceinline Nanoseconds Now()
{
    FileTime tTime;
    g_0000000141D1CA40((D2FileTimeStrc*)&tTime);
    union { struct { unsigned int nLow, nHigh; }; unsigned long long n; } tValue;
    tValue.nHigh = tTime.nHigh;
    tValue.nLow = tTime.nLow;
    const unsigned long long nNanos = (tValue.n - 0x19DB1DED53E8000ull) * 100;
    return Nanoseconds{ (long long)nNanos };
}

struct ILock
{
    virtual void Slot0();
    virtual void Enter(int nMode);
    virtual void Leave();
};
struct ScopedLock
{
    ILock* const pLock;

    __forceinline explicit ScopedLock(ILock* p) : pLock(p) { pLock->Enter(0); }
    __forceinline ~ScopedLock() { pLock->Leave(); }
};
struct Text
{
    const char* pData;                      // 0x00
};
struct Setting
{
    char a00[0x38];
    Text* pName;                            // 0x38
    Text* pValue;                           // 0x40
};
// Settings as they come from the service.
class Settings
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Settings& tFrom);   // 0x00000001413DF770

    __forceinline void CopyFrom(const Settings& tFrom)
    {
        if (&tFrom == this)
            return;
        Clear();
        MergeFrom(tFrom);
    }

    char a08[0x30];                         // 0x08
    Setting** ppSettings;                   // 0x38
    int nSettings;                          // 0x40
};
struct Worker
{
    void* pVtbl;                            // 0x00
    ILock* pLock;                           // 0x08
    char a10[0xDC - 0x10];
    int nAnswers;                           // 0xDC
    int nVersion;                           // 0xE0
    int nFailures;                          // 0xE4
    char aE8[8];
    Settings tSettings;                     // 0xF0
    char a138[0x198 - 0x138];
    Nanoseconds tUpdated;                   // 0x198
    char a1A0[0x1C8 - 0x1A0];
    unsigned long long nRetries;            // 0x1C8

    bool sub_0000000141375100(int nVersion, const char* szName, const char* szValue, Nanoseconds tNow);   // 0x0000000141375100
    void Tick();   // 0x0000000141374A50
};
void sub_0000000141374480(Worker* pWorker, int nDelay);   // 0x0000000141374480
struct ErrorCode
{
    int nCode;                              // 0x00
    int nDetail;                            // 0x04
};
struct OnSettings
{
    void* pUnused;                          // 0x00
    Worker* pWorker;                        // 0x08

    void Invoke(const ErrorCode* pError, const Settings* pSettings) const;
};

// The settings came: takes them over and starts the jobs they ask for. When they didn't, asks again after a while.
// 0x0000000141377230
void OnSettings::Invoke(const ErrorCode* pError, const Settings* pSettings) const
{
    const ErrorCode tError = *pError;
    if (tError.nCode == 0 && tError.nDetail == 0)
    {
        Worker* const p = pWorker;
        const int nVersion = ++p->nAnswers;
        const ScopedLock tGuard(p->pLock);
        p->tSettings.CopyFrom(*pSettings);
        p->nVersion = nVersion;
        const Nanoseconds tNow = Now();
        bool bChanged = false;
        Setting** const ppEnd = p->tSettings.ppSettings + p->tSettings.nSettings;
        for (Setting** pp = p->tSettings.ppSettings; pp != ppEnd; ++pp)
        {
            if (p->sub_0000000141375100(nVersion, (*pp)->pName->pData, (*pp)->pValue->pData, tNow))
                bChanged = true;
        }
        p->nRetries = 0;
        p->tUpdated = tNow;
        if (bChanged)
            p->Tick();
        return;
    }
    Worker* const p = pWorker;
    ++p->nFailures;
    p->nRetries = 0;
    sub_0000000141374480(p, 500);
}
