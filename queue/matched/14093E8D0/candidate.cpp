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

struct RefPtr_14093E8D0
{
    RefObject_00000001415BA1D0* p;
    RefPtr_14093E8D0& operator=(const RefPtr_14093E8D0& tOther);
};

// Copies pOther's object into pThis, taking a reference to the new object and dropping the old one; returns pThis.
// 0x000000014093E8D0
RefPtr_14093E8D0& RefPtr_14093E8D0::operator=(const RefPtr_14093E8D0& tOther)
{
    RefPtr_14093E8D0* pThis = this;
    RefObject_00000001415BA1D0* pObject = tOther.p;
    if (pObject != pThis->p)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
        RefObject_00000001415BA1D0* pOld = pThis->p;
        pThis->p = pObject;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefCount, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    return *this;
}
