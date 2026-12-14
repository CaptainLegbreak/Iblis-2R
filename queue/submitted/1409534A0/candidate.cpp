extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Counted_00000001409534A0
{
    virtual void Destroy(int nFlags);
    volatile long nUses;    // 0x08
};

void sub_0000000140F05020(Counted_00000001409534A0* pTarget, float fValue);   // 0x0000000140F05020

struct Owner_00000001409534A0
{
    unsigned char a00[0x18];
    Counted_00000001409534A0* pTarget;  // 0x18
    unsigned char a20[0x13];
    bool bOff;                          // 0x33
};

// Sets the off flag and, when it changes, sets the target's value to 0 when off and 1 when on.
// 0x00000001409534A0
void sub_00000001409534A0(Owner_00000001409534A0* pThis, bool bOff)
{
    if (pThis->bOff == bOff)
        return;
    Counted_00000001409534A0* pTarget = pThis->pTarget;
    pThis->bOff = bOff;
    if (pTarget)
    {
        _InterlockedIncrement(&pTarget->nUses);
        sub_0000000140F05020(pTarget, bOff ? 0.0f : 1.0f);
        if (_InterlockedExchangeAdd(&pTarget->nUses, -1) == 1)
        {
            pTarget->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pTarget, 0);
            else
                sub_00000001407E3030(pTarget, 0);
        }
    }
}
