struct Any_14053FF50;

struct TypeQuery_14053FF50
{
    int nKind;                              // 0x00
    int nTypeId;                            // 0x04
    struct { void* p0; void* p8; } tData;   // 0x08
};

typedef void* (*Manager_14053FF50)(int nOp, Any_14053FF50* pAny, TypeQuery_14053FF50* pQuery);

// A type-erased value: its first field is the manager that answers queries about the held value.
struct Any_14053FF50
{
    Manager_14053FF50 pfnManager;           // 0x00
};

int sub_00000001405421E0();   // 0x00000001405421E0
struct D2EventDispatcher;
void sub_00000001401B5690(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x00000001401B5690

inline void* Cast_14053FF50(Any_14053FF50* pAny)
{
    void* pValue = nullptr;
    TypeQuery_14053FF50 tQuery;
    tQuery.nKind = 0;
    tQuery.nTypeId = 0;
    tQuery.tData = {};
    pAny->pfnManager(8, pAny, &tQuery);
    sub_00000001405421E0();
    if (tQuery.nTypeId == sub_00000001405421E0())
    {
        Manager_14053FF50 pfnManager = pAny->pfnManager;
        pValue = pfnManager(4, pAny, nullptr);
    }
    return pValue;
}

// Gets the held value when its type matches and passes it on with the three arguments.
// 0x000000014053FF50
void sub_000000014053FF50(Any_14053FF50* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    sub_00000001401B5690((D2EventDispatcher*)(Cast_14053FF50(pAny)), pArg1, (const int*)pArg2, (const int*)pArg3);
}
