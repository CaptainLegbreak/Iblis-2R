struct Any_1405C1590;

struct TypeQuery_1405C1590
{
    int nKind;                              // 0x00
    int nTypeId;                            // 0x04
    struct { void* p0; void* p8; } tData;   // 0x08
};

typedef void* (*Manager_1405C1590)(int nOp, Any_1405C1590* pAny, TypeQuery_1405C1590* pQuery);

// A type-erased value: its first field is the manager that answers queries about the held value.
struct Any_1405C1590
{
    Manager_1405C1590 pfnManager;           // 0x00
};

int sub_00000001405DAA30();   // 0x00000001405DAA30
struct D2EventDispatcher;
void sub_00000001401B4F60(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x00000001401B4F60

inline void* Cast_1405C1590(Any_1405C1590* pAny)
{
    void* pValue = nullptr;
    TypeQuery_1405C1590 tQuery;
    tQuery.nKind = 0;
    tQuery.nTypeId = 0;
    tQuery.tData = {};
    pAny->pfnManager(8, pAny, &tQuery);
    sub_00000001405DAA30();
    if (tQuery.nTypeId == sub_00000001405DAA30())
    {
        Manager_1405C1590 pfnManager = pAny->pfnManager;
        pValue = pfnManager(4, pAny, nullptr);
    }
    return pValue;
}

// Gets the held value when its type matches and passes it on with the three arguments.
// 0x00000001405C1590
void sub_00000001405C1590(Any_1405C1590* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    sub_00000001401B4F60((D2EventDispatcher*)(Cast_1405C1590(pAny)), pArg1, (const int*)pArg2, (const int*)pArg3);
}
