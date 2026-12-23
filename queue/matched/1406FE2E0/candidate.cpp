struct Any_1406FE2E0;

struct TypeQuery_1406FE2E0
{
    int nKind;                              // 0x00
    int nTypeId;                            // 0x04
    struct { void* p0; void* p8; } tData;   // 0x08
};

typedef void* (*Manager_1406FE2E0)(int nOp, Any_1406FE2E0* pAny, TypeQuery_1406FE2E0* pQuery);

// A type-erased value: its first field is the manager that answers queries about the held value.
struct Any_1406FE2E0
{
    Manager_1406FE2E0 pfnManager;           // 0x00
};

int sub_0000000140701E30();   // 0x0000000140701E30
struct D2EventDispatcher;
void sub_00000001405C1770(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x00000001405C1770

inline void* Cast_1406FE2E0(Any_1406FE2E0* pAny)
{
    void* pValue = nullptr;
    TypeQuery_1406FE2E0 tQuery;
    tQuery.nKind = 0;
    tQuery.nTypeId = 0;
    tQuery.tData = {};
    pAny->pfnManager(8, pAny, &tQuery);
    sub_0000000140701E30();
    if (tQuery.nTypeId == sub_0000000140701E30())
    {
        Manager_1406FE2E0 pfnManager = pAny->pfnManager;
        pValue = pfnManager(4, pAny, nullptr);
    }
    return pValue;
}

// Gets the held value when its type matches and passes it on with the three arguments.
// 0x00000001406FE2E0
void sub_00000001406FE2E0(Any_1406FE2E0* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    sub_00000001405C1770((D2EventDispatcher*)(Cast_1406FE2E0(pAny)), pArg1, (const int*)pArg2, (const int*)pArg3);
}
