extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001415BA140)(void* pMemory, int nFlags);
extern Free_00000001415BA140 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_00000001415BA140
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

extern RefObject_00000001415BA140* g_0000000141E2A1F8;   // 0x0000000141E2A1F8

// 0x00000001415BA140
void sub_00000001415BA140()
{
    RefObject_00000001415BA140* pObject = g_0000000141E2A1F8;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        pObject->Destroy(0);
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(pObject, 0);
        }
        else
        {
            sub_00000001407E3030(pObject, 0);
        }
    }
}
