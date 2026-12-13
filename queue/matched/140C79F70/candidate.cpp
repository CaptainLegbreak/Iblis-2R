// Resets the object through 0x140C7B740 with the two pointers passed straight through, sets its state (+8) to 2
// and, when it was not idle before, stamps the time (+0xE8) in nanoseconds from the performance counter.

typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

struct sub_0000000140C79FE0_Object
{
    void* pUnk0x00;                                  // +0x00
    int nState;                                      // +0x08
    char pad0x0C[0xDC];
    unsigned __int64 nStartTime;                     // +0xE8
};

void sub_0000000140C7B740(sub_0000000140C79FE0_Object* pObject, void* pFirst, void* pSecond);   // 0x0000000140C7B740

// 0x0000000140C79F70
void sub_0000000140C79F70(sub_0000000140C79FE0_Object* pObject, void* pFirst, void* pSecond)
{
    sub_0000000140C7B740(pObject, pFirst, pSecond);
    int nPrevious = pObject->nState;
    pObject->nState = 2;
    if (nPrevious != 0)
    {
        __int64 counter;
        QueryPerformanceCounter(&counter);
        unsigned __int64 ticks = counter;
        unsigned __int64 frequency = g_0000000141D1CA38();
        unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
        pObject->nStartTime = now;
    }
}
