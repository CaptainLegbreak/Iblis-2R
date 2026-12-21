// Starts the object's clock at +0xC60: calls its two enable slots, stamps its first start time once
// (nanoseconds), marks it running with a cleared counter, and stamps this object's start time.
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Clock_140CDF050
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Enable48(bool bEnable);
    virtual void Enable50(bool bEnable);

    char unk0x08[0x90 - 0x08];
    int n90;                                // 0x90
    char unk0x94[0x144 - 0x94];
    bool bRunning;                          // 0x144
    bool bStarted;                          // 0x145
    char unk0x146[2];
    unsigned long long nFirstStart;         // 0x148

    void MarkStarted()
    {
        if (!bStarted)
        {
            nFirstStart = TIME_GetNanoseconds();
            *(volatile bool*)&bStarted = true;   // non-original: volatile keeps the flag store after the stamp (late LTCG inlining)
        }
    }
};

struct Object_140CDF050
{
    char unk0x00[0xC60];
    Clock_140CDF050* pClock;                // 0xC60
    unsigned long long nStart;              // 0xC68
};

// 0x0000000140CDF050
void sub_0000000140CDF050(Object_140CDF050* pObject)
{
    if (!pObject->pClock)
        return;
    pObject->pClock->Enable48(true);
    pObject->pClock->Enable50(true);
    pObject->pClock->MarkStarted();
    pObject->pClock->bRunning = true;
    pObject->pClock->n90 = 0;
    pObject->nStart = TIME_GetNanoseconds();
}
