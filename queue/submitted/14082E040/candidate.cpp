struct Holder_14082DFB0;
typedef void* (*Manage_14082DFB0)(int nOp, Holder_14082DFB0* pHolder, void* pArg);
void* sub_000000014083A420(int nOp, Holder_14082DFB0* pHolder, void* pArg);   // 0x000000014083A420
void sub_000000014005F410();   // 0x000000014005F410

struct Target_14082E040
{
    char unk0x00[0x90];
    void (*pfnNotify)(void* pValue);     // 0x90
};

struct Callable_14082E040
{
    void* (*pfnManage)(int nOperation, Callable_14082E040* pSelf, Callable_14082E040* pOther);   // 0x00
    char aStorage[0x18];                                                                         // 0x08
    Target_14082E040* pTarget;                                                                   // 0x20
};

struct Object_14082E040
{
    void (* volatile pfnManage)();       // 0x00: volatile keeps the store after the storage reset
    unsigned long long nStorage;         // 0x08
    char unk0x10[0x08];
    void (*pfnInvoke)();                 // 0x18
    void* pValue;                        // 0x20
};
struct Object_14082D4B0;
Object_14082D4B0* sub_000000014082D4B0();   // 0x000000014082D4B0

// Constructor: sets up the object's own handlers, then passes the source's value to its target's notifier and
// destroys the source (taken by value).
// 0x000000014082E040
Object_14082E040* sub_000000014082E040(Object_14082E040* pThis, Callable_14082E040* pSource)
{
    pThis->nStorage = 0;
    pThis->pfnManage = reinterpret_cast<void (*)()>(sub_000000014083A420);
    *(unsigned char*)&pThis->nStorage = 1;
    pThis->pfnInvoke = sub_000000014005F410;
    pThis->pValue = sub_000000014082D4B0();
    Target_14082E040* pTarget = pSource->pTarget;
    if (pTarget)
    {
        void (*pfnNotify)(void* pValue) = pTarget->pfnNotify;
        if (pfnNotify)
        {
            void* (*pfnManage)(int nOperation, Callable_14082E040* pSelf, Callable_14082E040* pOther) = pSource->pfnManage;
            pfnNotify(pfnManage(4, pSource, 0));
        }
    }
    pSource->pfnManage(2, pSource, 0);
    return pThis;
}
