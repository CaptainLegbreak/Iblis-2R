struct Holder_1407BCE70;
typedef void* (*Manage_1407BCE70)(int nOp, Holder_1407BCE70* pHolder, void* pArg);
void* sub_00000001407C9260(int nOp, Holder_1407BCE70* pHolder, void* pArg);   // 0x00000001407C9260
void sub_0000000140063C80();   // 0x0000000140063C80

struct Target_1407BCF00
{
    char unk0x00[0x90];
    void (*pfnNotify)(void* pValue);     // 0x90
};

struct Callable_1407BCF00
{
    void* (*pfnManage)(int nOperation, Callable_1407BCF00* pSelf, Callable_1407BCF00* pOther);   // 0x00
    char aStorage[0x18];                                                                         // 0x08
    Target_1407BCF00* pTarget;                                                                   // 0x20
};

struct Object_1407BCF00
{
    void (* volatile pfnManage)();       // 0x00: volatile keeps the store after the storage reset
    unsigned long long nStorage;         // 0x08
    char unk0x10[0x08];
    void (*pfnInvoke)();                 // 0x18
    void* pValue;                        // 0x20
};
struct Object_1407BC370;
Object_1407BC370* sub_00000001407BC370();   // 0x00000001407BC370

// Constructor: sets up the object's own handlers, then passes the source's value to its target's notifier and
// destroys the source (taken by value).
// 0x00000001407BCF00
Object_1407BCF00* sub_00000001407BCF00(Object_1407BCF00* pThis, Callable_1407BCF00* pSource)
{
    pThis->nStorage = 0;
    pThis->pfnManage = reinterpret_cast<void (*)()>(sub_00000001407C9260);
    *(unsigned char*)&pThis->nStorage = 1;
    pThis->pfnInvoke = sub_0000000140063C80;
    pThis->pValue = sub_00000001407BC370();
    Target_1407BCF00* pTarget = pSource->pTarget;
    if (pTarget)
    {
        void (*pfnNotify)(void* pValue) = pTarget->pfnNotify;
        if (pfnNotify)
        {
            void* (*pfnManage)(int nOperation, Callable_1407BCF00* pSelf, Callable_1407BCF00* pOther) = pSource->pfnManage;
            pfnNotify(pfnManage(4, pSource, 0));
        }
    }
    pSource->pfnManage(2, pSource, 0);
    return pThis;
}
