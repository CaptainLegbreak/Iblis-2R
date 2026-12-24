// Asks a type-erased holder for its type; when it holds the expected type, takes the object and passes it on.
struct TypeInfo_1408563B0
{
    int n0 = 0;
    int nTypeId = 0;   // 0x04
    struct { void* p0; void* p8; } tData{};   // 0x08
};

struct Holder_1408563B0
{
    void* (*pfnHandler)(int nOp, Holder_1408563B0* pHolder, void* pOut);
};

int sub_000000014085B580();   // 0x000000014085B580
struct D2EventDispatcher;
void sub_0000000140177610(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x0000000140177610

// 0x00000001408563B0
void sub_00000001408563B0(Holder_1408563B0* pHolder, void* pArg1, void* pArg2, void* pArg3)
{
    void* pObject = nullptr;
    TypeInfo_1408563B0 tInfo;
    pHolder->pfnHandler(8, pHolder, &tInfo);
    sub_000000014085B580();
    if (tInfo.nTypeId == sub_000000014085B580())
    {
        void* (*pfnHandler)(int, Holder_1408563B0*, void*) = pHolder->pfnHandler;
        pObject = pfnHandler(4, pHolder, nullptr);
    }
    sub_0000000140177610((D2EventDispatcher*)pObject, pArg1, (const int*)pArg2, (const int*)pArg3);
}
