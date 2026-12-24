extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Handle_0000000140F23F80
{
    Shared_00000001405A5060* pShared;
};

void sub_0000000140F17CF0(Handle_0000000140F23F80* pThis);   // 0x0000000140F17CF0

// 0x0000000140F179F0
void sub_0000000140F179F0(Handle_0000000140F23F80* pHolder)
{
    sub_0000000140F17CF0(pHolder);
    Shared_00000001405A5060* pShared = pHolder->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}
