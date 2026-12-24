// 0x0000000140E81C50  lane 2r-djd1
// Resets an intrusive reference holder: clears it and, when that was the last reference, destructs the object and
// frees it through the free hook (or the default free).

#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

class RefCounted_140E81C50
{
public:
    virtual void Destruct(int nFlags);          // slot 0
    long volatile nRefs;                        // 0x08
};

struct Ref_140E81C50
{
    RefCounted_140E81C50* pObject;
};

// 0x0000000140E81C50
Ref_140E81C50* sub_0000000140E81C50(Ref_140E81C50* pRef)
{
    RefCounted_140E81C50* pObject = pRef->pObject;
    if (pObject)
    {
        pRef->pObject = nullptr;
        if (_InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
        {
            pObject->Destruct(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pObject, 0);
            else
                sub_0000000140771F10(pObject, 0);
        }
    }
    return pRef;
}
