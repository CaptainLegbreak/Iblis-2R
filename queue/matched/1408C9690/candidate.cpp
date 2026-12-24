extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

// A counted reference: copying takes a reference, destroying drops it and frees the object on the last one.
struct SharedRef_1408C9690
{
    Shared_00000001405A5060* pShared;
    SharedRef_1408C9690(const SharedRef_1408C9690& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    ~SharedRef_1408C9690()
    {
        Shared_00000001405A5060** ppSharedLocal = &pShared;
    Shared_00000001405A5060**& ppShared = ppSharedLocal;
        Shared_00000001405A5060* p = *ppShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

struct Object_1408C9690
{
    char _unk0x000[0x2B8];
    SharedRef_1408C9690 tRef;   // 0x2B8
};

// 0x00000001408C9690
bool sub_00000001408C9690(Object_1408C9690* pThis)
{
    SharedRef_1408C9690 tCopy = pThis->tRef;
    return true;
}
