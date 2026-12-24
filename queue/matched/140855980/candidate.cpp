struct Any_140855980;

struct TypeQuery_140855980
{
    int nKind;                              // 0x00
    int nTypeId;                            // 0x04
    struct { void* p0; void* p8; } tData;   // 0x08
};

typedef void* (*Manager_140855980)(int nOp, Any_140855980* pAny, TypeQuery_140855980* pQuery);

// A type-erased value: its first field is the manager that answers queries about the held value.
struct Any_140855980
{
    Manager_140855980 pfnManager;           // 0x00
};

int sub_000000014085B6A0();   // 0x000000014085B6A0
struct D2EventDispatcher;
void sub_0000000140177610(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x0000000140177610

inline void* Cast_140855980(Any_140855980* pAny)
{
    void* pValue = nullptr;
    TypeQuery_140855980 tQuery;
    tQuery.nKind = 0;
    tQuery.nTypeId = 0;
    tQuery.tData = {};
    pAny->pfnManager(8, pAny, &tQuery);
    sub_000000014085B6A0();
    if (tQuery.nTypeId == sub_000000014085B6A0())
    {
        Manager_140855980 pfnManager = pAny->pfnManager;
        pValue = pfnManager(4, pAny, nullptr);
    }
    return pValue;
}

// Gets the held value when its type matches and passes it on with the three arguments.
// 0x0000000140855980
void sub_0000000140855980(Any_140855980* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140177610((D2EventDispatcher*)(Cast_140855980(pAny)), pArg1, (const int*)pArg2, (const int*)pArg3);
}
