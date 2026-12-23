// Asks a type-erased holder for its type; when it holds the expected type, takes the object and passes it on.
struct TypeInfo_14063E500
{
    int n0 = 0;
    int nTypeId = 0;   // 0x04
    struct { void* p0; void* p8; } tData{};   // 0x08
};

struct Holder_14063E500
{
    void* (*pfnHandler)(int nOp, Holder_14063E500* pHolder, void* pOut);
};

int sub_0000000140641D90();   // 0x0000000140641D90
struct D2EventDispatcher;
void sub_00000001405C1770(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x00000001405C1770

// 0x000000014063E500
void sub_000000014063E500(Holder_14063E500* pHolder, void* pArg1, void* pArg2, void* pArg3)
{
    void* pObject = nullptr;
    TypeInfo_14063E500 tInfo;
    pHolder->pfnHandler(8, pHolder, &tInfo);
    sub_0000000140641D90();
    if (tInfo.nTypeId == sub_0000000140641D90())
    {
        void* (*pfnHandler)(int, Holder_14063E500*, void*) = pHolder->pfnHandler;
        pObject = pfnHandler(4, pHolder, nullptr);
    }
    sub_00000001405C1770((D2EventDispatcher*)pObject, pArg1, (const int*)pArg2, (const int*)pArg3);
}
