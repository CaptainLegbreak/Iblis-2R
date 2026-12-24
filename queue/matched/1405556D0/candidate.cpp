struct Any_1405556D0;

struct TypeQuery_1405556D0
{
    int nKind;                              // 0x00
    int nTypeId;                            // 0x04
    struct { void* p0; void* p8; } tData;   // 0x08
};

typedef void* (*Manager_1405556D0)(int nOp, Any_1405556D0* pAny, TypeQuery_1405556D0* pQuery);

// A type-erased value: its first field is the manager that answers queries about the held value.
struct Any_1405556D0
{
    Manager_1405556D0 pfnManager;           // 0x00
};

int sub_000000014056AF80();   // 0x000000014056AF80
struct D2EventDispatcher;
void sub_0000000140177D40(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x0000000140177D40

inline void* Cast_1405556D0(Any_1405556D0* pAny)
{
    void* pValue = nullptr;
    TypeQuery_1405556D0 tQuery;
    tQuery.nKind = 0;
    tQuery.nTypeId = 0;
    tQuery.tData = {};
    pAny->pfnManager(8, pAny, &tQuery);
    sub_000000014056AF80();
    if (tQuery.nTypeId == sub_000000014056AF80())
    {
        Manager_1405556D0 pfnManager = pAny->pfnManager;
        pValue = pfnManager(4, pAny, nullptr);
    }
    return pValue;
}

// Gets the held value when its type matches and passes it on with the three arguments.
// 0x00000001405556D0
void sub_00000001405556D0(Any_1405556D0* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140177D40((D2EventDispatcher*)(Cast_1405556D0(pAny)), pArg1, (const int*)pArg2, (const int*)pArg3);
}
