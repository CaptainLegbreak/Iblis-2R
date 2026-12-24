struct Holder_1407BCE70;

typedef void* (*Manage_1407BCE70)(int nOp, Holder_1407BCE70* pHolder, void* pArg);
typedef void (*Free_1407BCE70)(void* pMemory, unsigned long long nSize);
typedef void (*Release_1407BCE70)(void* pObject);

struct Object_1407BC370
{
    char _unk0x00[0x90];
    Release_1407BCE70 pfnRelease;   // 0x90
};

struct Holder_1407BCE70
{
    Manage_1407BCE70 pfnManage;     // 0x00
    void* pObject;                  // 0x08
    void* p10;                      // 0x10
    Free_1407BCE70 pfnFree;         // 0x18
    Object_1407BC370* pHooks;        // 0x20
};

void* sub_00000001407C9260(int nOp, Holder_1407BCE70* pHolder, void* pArg);   // 0x00000001407C9260
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs sized operator delete; stored here as the holder's free function
Object_1407BC370* sub_00000001407BC370();   // 0x00000001407BC370

// Sets up an empty holder, then releases whatever the other holder held (its manager is called with op 4 to hand
// the object to the release hook, and op 2 to destroy it).
// 0x00000001407BCE70
Holder_1407BCE70* sub_00000001407BCE70(Holder_1407BCE70* pThis, Holder_1407BCE70* pOther)
{
    pThis->pObject = nullptr;
    pThis->pfnManage = sub_00000001407C9260;
    pThis->pfnFree = sub_0000000140063C80;
    pThis->pHooks = sub_00000001407BC370();
    if (pOther->pHooks)
    {
        Release_1407BCE70 pfnRelease = pOther->pHooks->pfnRelease;
        if (pfnRelease)
        {
            Manage_1407BCE70 pfnManage = pOther->pfnManage;
            pfnRelease(pfnManage(4, pOther, nullptr));
        }
    }
    pOther->pfnManage(2, pOther, nullptr);
    return pThis;
}
