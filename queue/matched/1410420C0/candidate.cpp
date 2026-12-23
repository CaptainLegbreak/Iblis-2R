extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

struct Shared_1415D8670
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;                    // 0x08
};

extern Shared_1415D8670* g_0000000141EBBCE0;   // 0x0000000141EBBCE0

// Stores pObject in the global reference at 0x141EBBCE0 (taking a reference, dropping the old one) and returns the
// global. The first argument is the global itself, which the original build specialised away and never reads.
// 0x00000001410420C0
Shared_1415D8670** sub_00000001410420C0(void* pUnused, Shared_1415D8670* pObject)
{
    if (pObject != g_0000000141EBBCE0)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefs);
        Shared_1415D8670* pOld = g_0000000141EBBCE0;
        g_0000000141EBBCE0 = pObject;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    return &g_0000000141EBBCE0;
}
