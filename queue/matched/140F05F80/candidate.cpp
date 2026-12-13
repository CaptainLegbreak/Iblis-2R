// 0x0000000140F05F80  lane 2r-djd1
// Resets an intrusive reference holder: clears it and, when that was the last reference, destructs the object and
// frees it through the free hook (or the default free).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

class RefCounted_140F05F80
{
public:
    virtual void Destruct(int nFlags);          // slot 0
    long volatile nRefs;                        // 0x08
};

struct Ref_140F05F80
{
    RefCounted_140F05F80* pObject;
};

// 0x0000000140F05F80
Ref_140F05F80* sub_0000000140F05F80(Ref_140F05F80* pRef)
{
    RefCounted_140F05F80* pObject = pRef->pObject;
    if (pObject)
    {
        pRef->pObject = nullptr;
        if (_InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
        {
            pObject->Destruct(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pObject, 0);
            else
                sub_00000001407E3030(pObject, 0);
        }
    }
    return pRef;
}
