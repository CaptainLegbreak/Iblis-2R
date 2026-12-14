void sub_000000014083A420();   // 0x000000014083A420
void sub_000000014005F410();   // 0x000000014005F410

struct Target_14082E160
{
    char unk0x00[0x90];
    void (*pfnNotify)(void* pValue);     // 0x90
};

struct Callable_14082E160
{
    void* (*pfnManage)(int nOperation, Callable_14082E160* pSelf, Callable_14082E160* pOther);   // 0x00
    char aStorage[0x18];                                                                         // 0x08
    Target_14082E160* pTarget;                                                                   // 0x20
};

struct Object_14082E160
{
    void (* volatile pfnManage)();       // 0x00: volatile keeps the store after the storage reset
    unsigned long long nStorage;         // 0x08
    char unk0x10[0x08];
    void (*pfnInvoke)();                 // 0x18
    void* pValue;                        // 0x20
};
void* sub_000000014082D4B0(Object_14082E160* pThis);   // 0x000000014082D4B0

// Constructor: sets up the object's own handlers, then passes the source's value to its target's notifier and
// destroys the source (taken by value).
// 0x000000014082E160
Object_14082E160* sub_000000014082E160(Object_14082E160* pThis, Callable_14082E160* pSource)
{
    pThis->nStorage = 0;
    pThis->pfnManage = sub_000000014083A420;
    *(unsigned char*)&pThis->nStorage = 3;
    pThis->pfnInvoke = sub_000000014005F410;
    pThis->pValue = sub_000000014082D4B0(pThis);
    Target_14082E160* pTarget = pSource->pTarget;
    if (pTarget)
    {
        void (*pfnNotify)(void* pValue) = pTarget->pfnNotify;
        if (pfnNotify)
        {
            void* (*pfnManage)(int nOperation, Callable_14082E160* pSelf, Callable_14082E160* pOther) = pSource->pfnManage;
            pfnNotify(pfnManage(4, pSource, 0));
        }
    }
    pSource->pfnManage(2, pSource, 0);
    return pThis;
}
