// Asks a type-erased holder for its type; when it holds the expected type, takes the object and passes it on.
struct TypeInfo_14055D050
{
    int n0 = 0;
    int nTypeId = 0;   // 0x04
    struct { void* p0; void* p8; } tData{};   // 0x08
};

struct Holder_14055D050
{
    void* (*pfnHandler)(int nOp, Holder_14055D050* pHolder, void* pOut);
};

int sub_00000001405705F0();   // 0x00000001405705F0
struct D2EventDispatcher;
void sub_0000000140177D40(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x0000000140177D40

// 0x000000014055D050
void sub_000000014055D050(Holder_14055D050* pHolder, void* pArg1, void* pArg2, void* pArg3)
{
    void* pObject = nullptr;
    TypeInfo_14055D050 tInfo;
    pHolder->pfnHandler(8, pHolder, &tInfo);
    sub_00000001405705F0();
    if (tInfo.nTypeId == sub_00000001405705F0())
    {
        void* (*pfnHandler)(int, Holder_14055D050*, void*) = pHolder->pfnHandler;
        pObject = pfnHandler(4, pHolder, nullptr);
    }
    sub_0000000140177D40((D2EventDispatcher*)pObject, pArg1, (const int*)pArg2, (const int*)pArg3);
}
