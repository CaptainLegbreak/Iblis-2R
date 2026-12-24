struct Any_14055D950;

struct TypeQuery_14055D950
{
    int nKind;                              // 0x00
    int nTypeId;                            // 0x04
    struct { void* p0; void* p8; } tData;   // 0x08
};

typedef void* (*Manager_14055D950)(int nOp, Any_14055D950* pAny, TypeQuery_14055D950* pQuery);

// A type-erased value: its first field is the manager that answers queries about the held value.
struct Any_14055D950
{
    Manager_14055D950 pfnManager;           // 0x00
};

int sub_0000000140570290();   // 0x0000000140570290
struct D2EventDispatcher;
void sub_0000000140177D40(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x0000000140177D40

inline void* Cast_14055D950(Any_14055D950* pAny)
{
    void* pValue = nullptr;
    TypeQuery_14055D950 tQuery;
    tQuery.nKind = 0;
    tQuery.nTypeId = 0;
    tQuery.tData = {};
    pAny->pfnManager(8, pAny, &tQuery);
    sub_0000000140570290();
    if (tQuery.nTypeId == sub_0000000140570290())
    {
        Manager_14055D950 pfnManager = pAny->pfnManager;
        pValue = pfnManager(4, pAny, nullptr);
    }
    return pValue;
}

// Gets the held value when its type matches and passes it on with the three arguments.
// 0x000000014055D950
void sub_000000014055D950(Any_14055D950* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140177D40((D2EventDispatcher*)(Cast_14055D950(pAny)), pArg1, (const int*)pArg2, (const int*)pArg3);
}
