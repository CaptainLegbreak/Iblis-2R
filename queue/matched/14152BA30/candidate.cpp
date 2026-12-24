extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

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

// 0x000000014152BA30
void sub_000000014152BA30()
{
    RefObject_000000014152BA30* pObject = g_0000000141D3AF50;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        pObject->Destroy(0);
        if (g_0000000141CF8068)
        {
            g_0000000141CF8068(pObject, 0);
        }
        else
        {
            sub_0000000140771F10(pObject, 0);
        }
    }
}
