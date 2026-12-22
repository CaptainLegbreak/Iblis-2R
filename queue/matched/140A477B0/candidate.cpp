// A time value kept in a one-member struct, as a duration or time-point type would be.
template <class T> struct OneMember { T v; };
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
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

// The device context: slot 29 is GetData (D3D11).
struct Context_140A477B0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28();
    virtual long GetData(void* pAsync, void* pData, unsigned int nDataSize, unsigned int nFlags);
};

struct Renderer_140A477B0
{
    char aUnk00[0x80];
    Context_140A477B0* pContext;            // 0x80
};

// Polls GetData while it returns S_FALSE, sleeping 1 ms between tries, until nTimeout nanoseconds have passed.
// 0x0000000140A477B0
long sub_0000000140A477B0(Renderer_140A477B0* pThis, void* pAsync, void* pData, unsigned int nDataSize, OneMember<long long> nTimeout)
{
    OneMember<unsigned long long> nStart = { TIME_GetNanoseconds() };
    long nResult = pThis->pContext->GetData(pAsync, pData, nDataSize, 0);
    while (nResult == 1)
    {
        if ((long long)(TIME_GetNanoseconds() - nStart.v) >= nTimeout.v)
            break;
        Sleep(1);
        nResult = pThis->pContext->GetData(pAsync, pData, nDataSize, 0);
    }
    return nResult;
}
