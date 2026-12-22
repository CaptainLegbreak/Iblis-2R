#include <chrono>
union _LARGE_INTEGER{long long QuadPart;};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER*);
using FrequencyGetter=long long(*)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
void sub_0000000140BD1C10(const char*,int,const char*,int,const char*,...); // 0x0000000140BD1C10

struct State_140C31D10
{
    virtual void Slot0();
    virtual void Resolve(void* pArtifact);  // 0x08
    virtual void Slot2();
    virtual void Process(void* pArtifact);  // 0x18
    virtual bool IsWaiting();               // 0x20

    int nState;                             // 0x08
    long long nTimeout;                     // 0x10
    long long nStamp;                       // 0x18
    char aUnknown20[8];
    int nErrorKind;                         // 0x28
    unsigned long long nError;              // 0x30
    unsigned long long n38;                 // 0x38
};

using Nanoseconds_140C31D10=std::chrono::duration<long long,std::nano>;

// Lets the state process the artifact; while it is running, it times out when it has waited longer than its limit.
// 0x0000000140C31D10
int sub_0000000140C31D10(State_140C31D10* pState, void* pArtifact)
{
    if (pArtifact)
        pState->Process(pArtifact);
    else
        sub_0000000140BD1C10("\"NetworkStateObject\"", 4, "<>", 0, "NULL State Artifact passed into Process");
    if (pState->nState == 2)
    {
        _LARGE_INTEGER counter;
        QueryPerformanceCounter(&counter);
        unsigned long long n = counter.QuadPart, f = g_0000000141D1CA38();
        auto time = Nanoseconds_140C31D10(n / f * 1000000000) + Nanoseconds_140C31D10(n % f * 1000000000 / f);
        if (pState->IsWaiting())
        {
            if ((time - Nanoseconds_140C31D10(pState->nStamp)).count() > pState->nTimeout)
            {
                pState->nState = 4;
                pState->nError = 666;
                pState->nErrorKind = 1;
                pState->n38 = 0;
            }
        }
        else
            pState->nStamp = time.count();
    }
    return pState->nState;
}
