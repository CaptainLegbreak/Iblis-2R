extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
extern const char g_00000001416C4158[];   // 0x00000001416C4158
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

struct Shared_0000000140EEC930
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct SharedRef_0000000140EEC930
{
    Shared_0000000140EEC930* pShared;

    ~SharedRef_0000000140EEC930()
    {
        Shared_0000000140EEC930* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

struct Object_0000000140EEC930
{
    const void* pVtbl;                      // 0x00
    char aPad08[0x10];
    char aBase18[0x38];                     // 0x18
    SharedRef_0000000140EEC930 tShared;     // 0x50
};

// Destructor: drops the reference to the shared object at 0x50 (the last one destroys it and frees it through the
// installed free hook, or the default free), then destroys the base part at 0x18.
// 0x0000000140EEC930
void sub_0000000140EEC930(void* pObject)
{
    Object_0000000140EEC930* pThis = static_cast<Object_0000000140EEC930*>(pObject);
    pThis->pVtbl = g_00000001416C4158;
    pThis->tShared.~SharedRef_0000000140EEC930();
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->aBase18);
}
