#include <atomic>

// The loader's job: its state is written by the worker with a locked instruction (0x14090DB20: lock cmpxchg and xchg on
// +0xC8), so it is an atomic.
struct State_1409061D0
{
    char unk0x00[0xC8];
    std::atomic<unsigned char> nState;          // 0xC8
};
struct Source_1409061D0
{
    char unk0x00[0x20];
    State_1409061D0* pState;                    // 0x20
    char unk0x28[0x38 - 0x28];
    bool bSecond;                               // 0x38
    char unk0x39[0x310 - 0x39];
    char aFirst[0x2C0];                         // 0x310
    char aSecond[1];                            // 0x5D0

    bool IsReady() const
    {
        const State_1409061D0* p = pState;
        __assume(p != nullptr);
        return p->nState == 4;
    }
};
struct Output_1409061D0
{
    char aFirst[24];                            // 0x00
    char aSecond[24];                           // 0x18
};
void sub_0000000140905E20(void* pUnused, void* pFrom, void* pTo, int nMode, void* pContext);   // 0x0000000140905E20
void sub_00000001409075C0(void* pTo, void* pFrom);   // 0x00000001409075C0

// Waits for the source to be ready, then fills the first part and, if there is one, the second; otherwise the second
// part is a copy of the first.
// 0x00000001409061D0
void sub_00000001409061D0(Output_1409061D0* pOut, Source_1409061D0* pSource, int nMode, void* pContext)
{
    while (!pSource->IsReady())
    {
    }
    sub_0000000140905E20(pOut, pSource->aFirst, pOut->aFirst, nMode, pContext);
    if (pSource->bSecond)
    {
        while (!pSource->IsReady())
        {
        }
        sub_0000000140905E20(pOut, pSource->aSecond, pOut->aSecond, nMode, pContext);
    }
    else
    {
        sub_00000001409075C0(pOut->aSecond, pOut->aFirst);
    }
}
