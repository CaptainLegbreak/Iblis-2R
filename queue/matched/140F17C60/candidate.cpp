extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140F17C60
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140F17C60
{
    Shared_0000000140F17C60* pShared;
};

struct Value_140F17C60
{
    SharedRef_0000000140F17C60 tShared;              // +0x00
    unsigned long long q08;                          // +0x08
};

struct Handle_0000000140F23F80;
void sub_0000000140F17CF0(Handle_0000000140F23F80* pThis);   // 0x0000000140F17CF0

// Copy assignment: copies the base part, then shares the other's object and copies the value at +8.
// 0x0000000140F17C60
Value_140F17C60* sub_0000000140F17C60(Value_140F17C60* pThis, const Value_140F17C60* pOther)
{
    sub_0000000140F17CF0(reinterpret_cast<Handle_0000000140F23F80*>(pThis));
    Shared_0000000140F17C60* pShared = pOther->tShared.pShared;
    Shared_0000000140F17C60* pOld = pThis->tShared.pShared;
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
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
    pThis->q08 = pOther->q08;
    return pThis;
}
