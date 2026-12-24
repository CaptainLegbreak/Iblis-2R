// Asks a type-erased holder for its type; when it holds the expected type, takes the object and passes it on.
struct TypeInfo_14055B850
{
    int n0 = 0;
    int nTypeId = 0;   // 0x04
    struct { void* p0; void* p8; } tData{};   // 0x08
};

struct Holder_14055B850
{
    void* (*pfnHandler)(int nOp, Holder_14055B850* pHolder, void* pOut);
};

int sub_0000000140570EF0();   // 0x0000000140570EF0
struct D2EventDispatcher;
void sub_0000000140177610(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x0000000140177610

// 0x000000014055B850
void sub_000000014055B850(Holder_14055B850* pHolder, void* pArg1, void* pArg2, void* pArg3)
{
    void* pObject = nullptr;
    TypeInfo_14055B850 tInfo;
    pHolder->pfnHandler(8, pHolder, &tInfo);
    sub_0000000140570EF0();
    if (tInfo.nTypeId == sub_0000000140570EF0())
    {
        void* (*pfnHandler)(int, Holder_14055B850*, void*) = pHolder->pfnHandler;
        pObject = pfnHandler(4, pHolder, nullptr);
    }
    sub_0000000140177610((D2EventDispatcher*)pObject, pArg1, (const int*)pArg2, (const int*)pArg3);
}
