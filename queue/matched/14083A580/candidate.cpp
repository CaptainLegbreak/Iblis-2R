struct Any_14083A580;

struct TypeQuery_14083A580
{
    int nKind;                              // 0x00
    int nTypeId;                            // 0x04
    struct { void* p0; void* p8; } tData;   // 0x08
};

typedef void* (*Manager_14083A580)(int nOp, Any_14083A580* pAny, TypeQuery_14083A580* pQuery);

// A type-erased value: its first field is the manager that answers queries about the held value.
struct Any_14083A580
{
    Manager_14083A580 pfnManager;           // 0x00
};

int sub_000000014083D430();   // 0x000000014083D430
struct D2EventDispatcher;
void sub_00000001405C1770(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x00000001405C1770

inline void* Cast_14083A580(Any_14083A580* pAny)
{
    void* pValue = nullptr;
    TypeQuery_14083A580 tQuery;
    tQuery.nKind = 0;
    tQuery.nTypeId = 0;
    tQuery.tData = {};
    pAny->pfnManager(8, pAny, &tQuery);
    sub_000000014083D430();
    if (tQuery.nTypeId == sub_000000014083D430())
    {
        Manager_14083A580 pfnManager = pAny->pfnManager;
        pValue = pfnManager(4, pAny, nullptr);
    }
    return pValue;
}

// Gets the held value when its type matches and passes it on with the three arguments.
// 0x000000014083A580
void sub_000000014083A580(Any_14083A580* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    sub_00000001405C1770((D2EventDispatcher*)(Cast_14083A580(pAny)), pArg1, (const int*)pArg2, (const int*)pArg3);
}
