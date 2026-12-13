extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
extern const char g_00000001417B1728[];   // 0x00000001417B1728
extern const char g_00000001417560E8[];   // 0x00000001417560E8

struct Shared_0000000140F70C60
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct SharedRef_0000000140F70C60
{
    Shared_0000000140F70C60* pShared;

    ~SharedRef_0000000140F70C60()
    {
        Shared_0000000140F70C60* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

struct Object_0000000140F70C60
{
    const void* pVtbl;                      // 0x00
    char aPad08[0x10];
    char aBase18[0x38];                     // 0x18
    SharedRef_0000000140F70C60 tShared;     // 0x50
};

// Destructor: drops the reference to the shared object at 0x50 (the last one destroys it and frees it through the
// installed free hook, or the default free), then destroys the base part at 0x18.
// 0x0000000140F70C60
void sub_0000000140F70C60(void* pObject)
{
    Object_0000000140F70C60* pThis = static_cast<Object_0000000140F70C60*>(pObject);
    pThis->pVtbl = g_00000001417B1728;
    pThis->tShared.~SharedRef_0000000140F70C60();
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->aBase18);
}
