extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140FA8220
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140FA8220
{
    Shared_0000000140FA8220* pShared;
};

struct Value_140FA8220
{
    SharedRef_0000000140FA8220 tShared;              // +0x00
    unsigned long long q08;                          // +0x08
};

void sub_0000000140FA82B0(Value_140FA8220* pThis, const Value_140FA8220* pOther);   // 0x0000000140FA82B0
// iblis: differs the base copy assignment: rdx still holds the other object at this call, so it takes both

// Copy assignment: copies the base part, then shares the other's object and copies the value at +8.
// 0x0000000140FA8220
Value_140FA8220* sub_0000000140FA8220(Value_140FA8220* pThis, const Value_140FA8220* pOther)
{
    sub_0000000140FA82B0(pThis, pOther);
    Shared_0000000140FA8220* pShared = pOther->tShared.pShared;
    Shared_0000000140FA8220* pOld = pThis->tShared.pShared;
    if (pShared != pOld)
    {
        if (pShared)
        {
            _InterlockedIncrement(&pShared->nRefs);
            pOld = pThis->tShared.pShared;
        }
        pThis->tShared.pShared = pShared;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    pThis->q08 = pOther->q08;
    return pThis;
}
