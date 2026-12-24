extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_000000014152BA30
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

extern RefObject_000000014152BA30* g_0000000141D3AF50;   // 0x0000000141D3AF50

// Stores pObject in the global reference at 0x141D3AF50 (taking a reference, dropping the old one) and returns the
// global. The first argument is the global itself, which the original build specialised away and never reads.
// 0x0000000140776AA0
RefObject_000000014152BA30** sub_0000000140776AA0(void* pUnused, RefObject_000000014152BA30* pObject)
{
    if (pObject != g_0000000141D3AF50)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
        RefObject_000000014152BA30* pOld = g_0000000141D3AF50;
        g_0000000141D3AF50 = pObject;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefCount, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
    return &g_0000000141D3AF50;
}
