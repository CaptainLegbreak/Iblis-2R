// Runs the owner's job on its worker object with the floating-point mode set for it (flush denormals to zero,
// exceptions masked), then restores the mode; false when there is no worker.
#include <xmmintrin.h>

extern "C" unsigned int __cdecl _clearfp();
unsigned int sub_0000000141585EC0(unsigned int nNew, unsigned int nMask);   // 0x0000000141585EC0
// iblis: differs this is _controlfp: the new control word and the mask, and it returns the previous control word

struct Worker_14092ABE0
{
    virtual void Slot00();
    virtual void Release();
    virtual void Run(void* pJob);
    long volatile nRefs;
};
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Owner_14092ABE0;
void sub_00000001407FFD60(void* pSource, Worker_14092ABE0** ppWorker, int nFlags);   // 0x00000001407FFD60
void* sub_000000014092AFC0(Owner_14092ABE0* pOwner);   // 0x000000014092AFC0

// The job run with the floating-point mode set, as a scoped guard does it.
static __forceinline bool RunInFpMode_14092ABE0(Owner_14092ABE0* pOwner, Worker_14092ABE0* p, Worker_14092ABE0** ppWorker)
{
    unsigned int nCsr = _mm_getcsr();
    _mm_setcsr(nCsr | 0x8040);
    unsigned int nControl = sub_0000000141585EC0(0, 0);
    sub_0000000141585EC0(0x8001F, 0x8001F);
    p->Run(sub_000000014092AFC0(pOwner));
    if (_InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        (*ppWorker)->Release();
    _clearfp();
    sub_0000000141585EC0(nControl, 0x8001F);
    _mm_setcsr(nCsr);
    return true;
}

// 0x000000014092ABE0
bool sub_000000014092ABE0(Owner_14092ABE0* pOwner)
{
    Worker_14092ABE0* pWorker = nullptr;
    sub_00000001407FFD60((char*)pOwner + 0x410, &pWorker, 0);
    Worker_14092ABE0* p = pWorker;
    if (!p)
        return false;
    return RunInFpMode_14092ABE0(pOwner, p, &pWorker);
}
