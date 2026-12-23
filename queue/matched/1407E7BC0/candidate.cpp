extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_00000001415BA1D0
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

extern RefObject_00000001415BA1D0* g_0000000141E2A200;   // 0x0000000141E2A200

// Stores pObject in the global reference at 0x141E2A200 (taking a reference, dropping the old one) and returns the
// global. The first argument is the global itself, which the original build specialised away and never reads.
// 0x00000001407E7BC0
RefObject_00000001415BA1D0** sub_00000001407E7BC0(void* pUnused, RefObject_00000001415BA1D0* pObject)
{
    if (pObject != g_0000000141E2A200)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
        RefObject_00000001415BA1D0* pOld = g_0000000141E2A200;
        g_0000000141E2A200 = pObject;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefCount, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    return &g_0000000141E2A200;
}
