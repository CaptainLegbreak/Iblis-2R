struct Callable_1401AE050;
typedef void* (*Manager_1401AE050)(int nOp, Callable_1401AE050* pSource, Callable_1401AE050* pDest);

struct Callable_1401AE050
{
    Manager_1401AE050 pfnManager;       // 0x00
    void* pData;                        // 0x08
    void* pExtra;                       // 0x10
};

struct Storage_1408C91E0;
int sub_0000000140087430();   // 0x0000000140087430
void* sub_00000001408C91E0(int nOp, Storage_1408C91E0* pSrc, void* pDst);   // 0x00000001408C91E0
void sub_000000014005F410();   // 0x000000014005F410
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

typedef void (*Release_140889720)(void* pData);
struct Object_140889720
{
    char _unk0x00[0x90];
    Release_140889720 pfnRelease;       // 0x90
};
Object_140889720* sub_0000000140889720();   // 0x0000000140889720

struct Task_1408B0BE0
{
    Callable_1401AE050 tCallback;       // 0x00
    void (*pfnDone)();                  // 0x18
    Object_140889720* pOwner;           // 0x20

    // non-original: stands in for the templated constructor that stores a lambda; the lambda's manager is
    // the separately compiled 0x1408C91E0, so the manager is passed in rather than deduced
    template <class TManager>
    Task_1408B0BE0(TManager pfnManager, void* pData, void (*pfnDoneIn)(), Object_140889720* pOwnerIn)
    {
        tCallback.pfnManager = reinterpret_cast<Manager_1401AE050>(pfnManager);
        tCallback.pData = pData;
        pfnDone = pfnDoneIn;
        pOwner = pOwnerIn;
    }

    ~Task_1408B0BE0()
    {
        if (pOwner)
        {
            if (Release_140889720 pfnRelease = pOwner->pfnRelease)
                pfnRelease(tCallback.pfnManager(4, &tCallback, nullptr));
        }
        tCallback.pfnManager(2, &tCallback, nullptr);
    }

    Task_1408B0BE0(void* pContext);
};

// 0x00000001408B0BE0
Task_1408B0BE0::Task_1408B0BE0(void* pContext)
{
    tCallback.pfnManager = reinterpret_cast<Manager_1401AE050>(sub_0000000140087430);
    tCallback.pData = nullptr;
    tCallback.pExtra = nullptr;
    pfnDone = nullptr;
    pOwner = nullptr;
    Task_1408B0BE0 tTemp(sub_00000001408C91E0, pContext, sub_000000014005F410, sub_0000000140889720());
    sub_00000001401AE050(&tTemp.tCallback, &tCallback);
    void (*pfn)() = pfnDone;
    pfnDone = tTemp.pfnDone;
    tTemp.pfnDone = pfn;
    Object_140889720* pObj = pOwner;
    pOwner = tTemp.pOwner;
    tTemp.pOwner = pObj;
}
