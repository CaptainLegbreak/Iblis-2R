// Runs the owner's job on its worker object with the floating-point mode set for it (flush denormals to zero,
// exceptions masked), then restores the mode; false when there is no worker.
#include <xmmintrin.h>

extern "C" unsigned int __cdecl _clearfp();
unsigned int sub_00000001414F77A0(unsigned int nNew, unsigned int nMask);   // 0x00000001414F77A0
// iblis: differs this is _controlfp: the new control word and the mask, and it returns the previous control word

struct Worker_1408B9610
{
    virtual void Slot00();
    virtual void Release();
    virtual void Run(void* pJob);
    long volatile nRefs;
};
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Owner_1408B9610;
void sub_000000014078EC40(void* pSource, Worker_1408B9610** ppWorker, int nFlags);   // 0x000000014078EC40
void* sub_00000001408B99F0(Owner_1408B9610* pOwner);   // 0x00000001408B99F0

// The job run with the floating-point mode set, as a scoped guard does it.
static __forceinline bool RunInFpMode_1408B9610(Owner_1408B9610* pOwner, Worker_1408B9610* p, Worker_1408B9610** ppWorker)
{
    unsigned int nCsr = _mm_getcsr();
    _mm_setcsr(nCsr | 0x8040);
    unsigned int nControl = sub_00000001414F77A0(0, 0);
    sub_00000001414F77A0(0x8001F, 0x8001F);
    p->Run(sub_00000001408B99F0(pOwner));
    if (_InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        (*ppWorker)->Release();
    _clearfp();
    sub_00000001414F77A0(nControl, 0x8001F);
    _mm_setcsr(nCsr);
    return true;
}

// 0x00000001408B9610
bool sub_00000001408B9610(Owner_1408B9610* pOwner)
{
    Worker_1408B9610* pWorker = nullptr;
    sub_000000014078EC40((char*)pOwner + 0x410, &pWorker, 0);
    Worker_1408B9610* p = pWorker;
    if (!p)
        return false;
    return RunInFpMode_1408B9610(pOwner, p, &pWorker);
}
