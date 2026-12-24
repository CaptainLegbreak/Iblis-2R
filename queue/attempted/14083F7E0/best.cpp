struct Callable_140170700;
typedef void* (*Manager_140170700)(int nOp, Callable_140170700* pSource, Callable_140170700* pDest);

struct Callable_140170700
{
    Manager_140170700 pfnManager;       // 0x00
    void* pData;                        // 0x08
    void* pExtra;                       // 0x10
};

struct Storage_140857CE0;
int sub_0000000140078600();   // 0x0000000140078600
void* sub_0000000140857CE0(int nOp, Storage_140857CE0* pSrc, void* pDst);   // 0x0000000140857CE0
void sub_0000000140063C80();   // 0x0000000140063C80
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

typedef void (*Release_140818380)(void* pData);
struct Object_140818380
{
    char _unk0x00[0x90];
    Release_140818380 pfnRelease;       // 0x90
};
Object_140818380* sub_0000000140818380();   // 0x0000000140818380

struct Task_14083F7E0
{
    Callable_140170700 tCallback;       // 0x00
    void (*pfnDone)();                  // 0x18
    Object_140818380* pOwner;           // 0x20

    // non-original: stands in for the templated constructor that stores a lambda; the lambda's manager is
    // the separately compiled 0x140857CE0, so the manager is passed in rather than deduced
    template <class TManager>
    Task_14083F7E0(TManager pfnManager, void* pData, void (*pfnDoneIn)(), Object_140818380* pOwnerIn)
    {
        tCallback.pfnManager = reinterpret_cast<Manager_140170700>(pfnManager);
        tCallback.pData = pData;
        pfnDone = pfnDoneIn;
        pOwner = pOwnerIn;
    }

    ~Task_14083F7E0()
    {
        if (pOwner)
        {
            if (Release_140818380 pfnRelease = pOwner->pfnRelease)
                pfnRelease(tCallback.pfnManager(4, &tCallback, nullptr));
        }
        tCallback.pfnManager(2, &tCallback, nullptr);
    }

    Task_14083F7E0(void* pContext);
};

// 0x000000014083F7E0
Task_14083F7E0::Task_14083F7E0(void* pContext)
{
    tCallback.pfnManager = reinterpret_cast<Manager_140170700>(sub_0000000140078600);
    tCallback.pData = nullptr;
    tCallback.pExtra = nullptr;
    pfnDone = nullptr;
    pOwner = nullptr;
    Task_14083F7E0 tTemp(sub_0000000140857CE0, pContext, sub_0000000140063C80, sub_0000000140818380());
    sub_0000000140170700(&tTemp.tCallback, &tCallback);
    void (*pfn)() = pfnDone;
    pfnDone = tTemp.pfnDone;
    tTemp.pfnDone = pfn;
    Object_140818380* pObj = pOwner;
    pOwner = tTemp.pOwner;
    tTemp.pOwner = pObj;
}
