struct Any_14053F450;

struct TypeQuery_14053F450
{
    int nKind;                              // 0x00
    int nTypeId;                            // 0x04
    struct { void* p0; void* p8; } tData;   // 0x08
};

typedef void* (*Manager_14053F450)(int nOp, Any_14053F450* pAny, TypeQuery_14053F450* pQuery);

// A type-erased value: its first field is the manager that answers queries about the held value.
struct Any_14053F450
{
    Manager_14053F450 pfnManager;           // 0x00
};

int sub_0000000140542540();   // 0x0000000140542540
struct D2EventDispatcher;
void sub_00000001401B4F60(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x00000001401B4F60

inline void* Cast_14053F450(Any_14053F450* pAny)
{
    void* pValue = nullptr;
    TypeQuery_14053F450 tQuery;
    tQuery.nKind = 0;
    tQuery.nTypeId = 0;
    tQuery.tData = {};
    pAny->pfnManager(8, pAny, &tQuery);
    sub_0000000140542540();
    if (tQuery.nTypeId == sub_0000000140542540())
    {
        Manager_14053F450 pfnManager = pAny->pfnManager;
        pValue = pfnManager(4, pAny, nullptr);
    }
    return pValue;
}

// Gets the held value when its type matches and passes it on with the three arguments.
// 0x000000014053F450
void sub_000000014053F450(Any_14053F450* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    sub_00000001401B4F60((D2EventDispatcher*)(Cast_14053F450(pAny)), pArg1, (const int*)pArg2, (const int*)pArg3);
}
