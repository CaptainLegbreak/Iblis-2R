// Resets the object through 0x140BFFE60 with the two pointers passed straight through, sets its state (+8) to 2
// and, when it was not idle before, stamps the time (+0xE8) in nanoseconds from the performance counter.

typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct Session_140BFFE60
{
    void* pUnk0x00;                                  // +0x00
    int nState;                                      // +0x08
    char pad0x0C[0xDC];
    unsigned __int64 nStartTime;                     // +0xE8
};

void sub_0000000140BFFE60(Session_140BFFE60* pSession, unsigned long long nError, const char* szText);   // 0x0000000140BFFE60

// 0x0000000140BFE930
void sub_0000000140BFE930(Session_140BFFE60* pObject, void* pFirst, void* pSecond)
{
    sub_0000000140BFFE60(pObject, (unsigned long long)pFirst, (const char*)pSecond);
    int nPrevious = pObject->nState;
    pObject->nState = 2;
    if (nPrevious != 0)
    {
        __int64 counter;
        QueryPerformanceCounter(&counter);
        unsigned __int64 ticks = counter;
        unsigned __int64 frequency = g_0000000141C2D860();
        unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
        pObject->nStartTime = now;
    }
}
