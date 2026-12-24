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

struct RefPtr_1408CD060
{
    RefObject_000000014152BA30* p;
    RefPtr_1408CD060& operator=(const RefPtr_1408CD060& tOther);
};

// Copies pOther's object into pThis, taking a reference to the new object and dropping the old one; returns pThis.
// 0x00000001408CD060
RefPtr_1408CD060& RefPtr_1408CD060::operator=(const RefPtr_1408CD060& tOther)
{
    RefPtr_1408CD060* pThis = this;
    RefObject_000000014152BA30* pObject = tOther.p;
    if (pObject != pThis->p)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
        RefObject_000000014152BA30* pOld = pThis->p;
        pThis->p = pObject;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefCount, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
    return *this;
}
