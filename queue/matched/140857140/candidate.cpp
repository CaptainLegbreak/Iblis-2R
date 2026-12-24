// Asks a type-erased holder for its type; when it holds the expected type, takes the object and passes it on.
struct TypeInfo_140857140
{
    int n0 = 0;
    int nTypeId = 0;   // 0x04
    struct { void* p0; void* p8; } tData{};   // 0x08
};

struct Holder_140857140
{
    void* (*pfnHandler)(int nOp, Holder_140857140* pHolder, void* pOut);
};

int sub_000000014085B460();   // 0x000000014085B460
struct D2EventDispatcher;
void sub_0000000140177610(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x0000000140177610

// 0x0000000140857140
void sub_0000000140857140(Holder_140857140* pHolder, void* pArg1, void* pArg2, void* pArg3)
{
    void* pObject = nullptr;
    TypeInfo_140857140 tInfo;
    pHolder->pfnHandler(8, pHolder, &tInfo);
    sub_000000014085B460();
    if (tInfo.nTypeId == sub_000000014085B460())
    {
        void* (*pfnHandler)(int, Holder_140857140*, void*) = pHolder->pfnHandler;
        pObject = pfnHandler(4, pHolder, nullptr);
    }
    sub_0000000140177610((D2EventDispatcher*)pObject, pArg1, (const int*)pArg2, (const int*)pArg3);
}
