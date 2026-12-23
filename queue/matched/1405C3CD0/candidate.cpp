struct Any_1405C3CD0;

struct TypeQuery_1405C3CD0
{
    int nKind;                              // 0x00
    int nTypeId;                            // 0x04
    struct { void* p0; void* p8; } tData;   // 0x08
};

typedef void* (*Manager_1405C3CD0)(int nOp, Any_1405C3CD0* pAny, TypeQuery_1405C3CD0* pQuery);

// A type-erased value: its first field is the manager that answers queries about the held value.
struct Any_1405C3CD0
{
    Manager_1405C3CD0 pfnManager;           // 0x00
};

int sub_00000001405D9CB0();   // 0x00000001405D9CB0
struct D2EventDispatcher;
void sub_00000001405C1D50(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x00000001405C1D50

inline void* Cast_1405C3CD0(Any_1405C3CD0* pAny)
{
    void* pValue = nullptr;
    TypeQuery_1405C3CD0 tQuery;
    tQuery.nKind = 0;
    tQuery.nTypeId = 0;
    tQuery.tData = {};
    pAny->pfnManager(8, pAny, &tQuery);
    sub_00000001405D9CB0();
    if (tQuery.nTypeId == sub_00000001405D9CB0())
    {
        Manager_1405C3CD0 pfnManager = pAny->pfnManager;
        pValue = pfnManager(4, pAny, nullptr);
    }
    return pValue;
}

// Gets the held value when its type matches and passes it on with the three arguments.
// 0x00000001405C3CD0
void sub_00000001405C3CD0(Any_1405C3CD0* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    sub_00000001405C1D50((D2EventDispatcher*)(Cast_1405C3CD0(pAny)), pArg1, (const int*)pArg2, (const int*)pArg3);
}
