extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_140F31C20
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

struct Holder_140F31C20
{
    RefObject_140F31C20* pObject;

    void sub_0000000140F31C80();   // 0x0000000140F31C80
    void Release();
};

// 0x0000000140F31C20
void Holder_140F31C20::Release()
{
    sub_0000000140F31C80();
    RefObject_140F31C20* pRef = pObject;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefCount, -1) == 1)
    {
        pRef->Destroy(0);
        if (g_0000000141CF8068)
        {
            g_0000000141CF8068(pRef, 0);
        }
        else
        {
            sub_0000000140771F10(pRef, 0);
        }
    }
}
