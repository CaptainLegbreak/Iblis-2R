struct Any_1406FD580;

struct TypeQuery_1406FD580
{
    int nKind;                              // 0x00
    int nTypeId;                            // 0x04
    struct { void* p0; void* p8; } tData;   // 0x08
};

typedef void* (*Manager_1406FD580)(int nOp, Any_1406FD580* pAny, TypeQuery_1406FD580* pQuery);

// A type-erased value: its first field is the manager that answers queries about the held value.
struct Any_1406FD580
{
    Manager_1406FD580 pfnManager;           // 0x00
};

int sub_0000000140701F50();   // 0x0000000140701F50
struct D2EventDispatcher;
void sub_00000001405C1770(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x00000001405C1770

inline void* Cast_1406FD580(Any_1406FD580* pAny)
{
    void* pValue = nullptr;
    TypeQuery_1406FD580 tQuery;
    tQuery.nKind = 0;
    tQuery.nTypeId = 0;
    tQuery.tData = {};
    pAny->pfnManager(8, pAny, &tQuery);
    sub_0000000140701F50();
    if (tQuery.nTypeId == sub_0000000140701F50())
    {
        Manager_1406FD580 pfnManager = pAny->pfnManager;
        pValue = pfnManager(4, pAny, nullptr);
    }
    return pValue;
}

// Gets the held value when its type matches and passes it on with the three arguments.
// 0x00000001406FD580
void sub_00000001406FD580(Any_1406FD580* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    sub_00000001405C1770((D2EventDispatcher*)(Cast_1406FD580(pAny)), pArg1, (const int*)pArg2, (const int*)pArg3);
}
