extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001407E7BC0)(void* pMemory, int nFlags);
extern Free_00000001407E7BC0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_00000001415BA1D0
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

inline void ReleaseRef(RefObject_00000001415BA1D0* pObject)
{
    if (_InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        pObject->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pObject, 0);
        else
            sub_00000001407E3030(pObject, 0);
    }
}

struct Holder_0000000140F80D70
{
    char unk0x00[0x60];
    void* p60;                                  // 0x60
    char unk0x68[0x70 - 0x68];
    void* p70;                                  // 0x70
    RefObject_00000001415BA1D0* pRef;           // 0x78
};

void sub_0000000140F0A5F0(Holder_0000000140F80D70* pHolder);   // 0x0000000140F0A5F0

// Clears the holder's pointers, drops its reference, then runs the base reset.
// 0x0000000140F80D70
void sub_0000000140F80D70(Holder_0000000140F80D70* pHolder)
{
    pHolder->p60 = nullptr;
    pHolder->p70 = nullptr;
    if (RefObject_00000001415BA1D0* pRef = pHolder->pRef)
    {
        pHolder->pRef = nullptr;
        ReleaseRef(pRef);
    }
    sub_0000000140F0A5F0(pHolder);
}
