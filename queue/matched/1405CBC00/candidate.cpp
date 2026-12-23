// Asks a type-erased holder for its type; when it holds the expected type, takes the object and passes it on.
struct TypeInfo_1405CBC00
{
    int n0 = 0;
    int nTypeId = 0;   // 0x04
    struct { void* p0; void* p8; } tData{};   // 0x08
};

struct Holder_1405CBC00
{
    void* (*pfnHandler)(int nOp, Holder_1405CBC00* pHolder, void* pOut);
};

int sub_00000001405DF1A0();   // 0x00000001405DF1A0
struct D2EventDispatcher;
void sub_00000001405C1D50(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x00000001405C1D50

// 0x00000001405CBC00
void sub_00000001405CBC00(Holder_1405CBC00* pHolder, void* pArg1, void* pArg2, void* pArg3)
{
    void* pObject = nullptr;
    TypeInfo_1405CBC00 tInfo;
    pHolder->pfnHandler(8, pHolder, &tInfo);
    sub_00000001405DF1A0();
    if (tInfo.nTypeId == sub_00000001405DF1A0())
    {
        void* (*pfnHandler)(int, Holder_1405CBC00*, void*) = pHolder->pfnHandler;
        pObject = pfnHandler(4, pHolder, nullptr);
    }
    sub_00000001405C1D50((D2EventDispatcher*)pObject, pArg1, (const int*)pArg2, (const int*)pArg3);
}
