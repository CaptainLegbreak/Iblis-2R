struct Holder_14082DFB0;

typedef void* (*Manage_14082DFB0)(int nOp, Holder_14082DFB0* pHolder, void* pArg);
typedef void (*Free_14082DFB0)(void* pMemory, unsigned long long nSize);
typedef void (*Release_14082DFB0)(void* pObject);

struct Object_14082D4B0
{
    char _unk0x00[0x90];
    Release_14082DFB0 pfnRelease;   // 0x90
};

struct Holder_14082DFB0
{
    Manage_14082DFB0 pfnManage;     // 0x00
    void* pObject;                  // 0x08
    void* p10;                      // 0x10
    Free_14082DFB0 pfnFree;         // 0x18
    Object_14082D4B0* pHooks;        // 0x20
};

void* sub_000000014083A420(int nOp, Holder_14082DFB0* pHolder, void* pArg);   // 0x000000014083A420
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs sized operator delete; stored here as the holder's free function
Object_14082D4B0* sub_000000014082D4B0();   // 0x000000014082D4B0

// Sets up an empty holder, then releases whatever the other holder held (its manager is called with op 4 to hand
// the object to the release hook, and op 2 to destroy it).
// 0x000000014082DFB0
Holder_14082DFB0* sub_000000014082DFB0(Holder_14082DFB0* pThis, Holder_14082DFB0* pOther)
{
    pThis->pObject = nullptr;
    pThis->pfnManage = sub_000000014083A420;
    pThis->pfnFree = sub_000000014005F410;
    pThis->pHooks = sub_000000014082D4B0();
    if (pOther->pHooks)
    {
        Release_14082DFB0 pfnRelease = pOther->pHooks->pfnRelease;
        if (pfnRelease)
        {
            Manage_14082DFB0 pfnManage = pOther->pfnManage;
            pfnRelease(pfnManage(4, pOther, nullptr));
        }
    }
    pOther->pfnManage(2, pOther, nullptr);
    return pThis;
}
