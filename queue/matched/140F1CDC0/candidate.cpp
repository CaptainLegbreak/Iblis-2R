extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Shared_140F1CDC0 { virtual void Destroy(int nFlags); long nRefCount; };
struct Owner_140F1CDC0 { char aUnk00[0x60]; Shared_140F1CDC0* pShared; char aUnk68[0x28]; void* p90; void* p98; void* pA0; };
struct Object_140E862C0;
void sub_0000000140E862C0(Object_140E862C0* pObject);   // 0x0000000140E862C0
// 0x0000000140F1CDC0
void sub_0000000140F1CDC0(Owner_140F1CDC0* pOwner)
{
    Shared_140F1CDC0* pShared = pOwner->pShared;
    if (pShared)
    {
        pOwner->pShared = 0;
        if (_InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pShared, 0);
            else
                sub_0000000140771F10(pShared, 0);
        }
    }
    pOwner->p90 = 0;
    pOwner->p98 = 0;
    pOwner->pA0 = 0;
    sub_0000000140E862C0(reinterpret_cast<Object_140E862C0*>(pOwner));
}
