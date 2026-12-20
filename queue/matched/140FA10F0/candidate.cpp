extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Shared_140FA10F0 { virtual void Destroy(int nFlags); long nRefCount; };
struct Owner_140FA10F0 { char aUnk00[0x60]; Shared_140FA10F0* pShared; char aUnk68[0x28]; void* p90; void* p98; void* pA0; };
struct Object_140F0A5F0;
void sub_0000000140F0A5F0(Object_140F0A5F0* pObject);   // 0x0000000140F0A5F0
// 0x0000000140FA10F0
void sub_0000000140FA10F0(Owner_140FA10F0* pOwner)
{
    Shared_140FA10F0* pShared = pOwner->pShared;
    if (pShared)
    {
        pOwner->pShared = 0;
        if (_InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
    pOwner->p90 = 0;
    pOwner->p98 = 0;
    pOwner->pA0 = 0;
    sub_0000000140F0A5F0(reinterpret_cast<Object_140F0A5F0*>(pOwner));
}
