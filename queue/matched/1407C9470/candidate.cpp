struct Any_1407C9470;

struct TypeQuery_1407C9470
{
    int nKind;                              // 0x00
    int nTypeId;                            // 0x04
    struct { void* p0; void* p8; } tData;   // 0x08
};

typedef void* (*Manager_1407C9470)(int nOp, Any_1407C9470* pAny, TypeQuery_1407C9470* pQuery);

// A type-erased value: its first field is the manager that answers queries about the held value.
struct Any_1407C9470
{
    Manager_1407C9470 pfnManager;           // 0x00
};

int sub_00000001407CC210();   // 0x00000001407CC210
struct D2EventDispatcher;
void sub_0000000140177610(D2EventDispatcher* pDispatcher, void* pContext, const int* pFirst, const int* pLast);   // 0x0000000140177610

inline void* Cast_1407C9470(Any_1407C9470* pAny)
{
    void* pValue = nullptr;
    TypeQuery_1407C9470 tQuery;
    tQuery.nKind = 0;
    tQuery.nTypeId = 0;
    tQuery.tData = {};
    pAny->pfnManager(8, pAny, &tQuery);
    sub_00000001407CC210();
    if (tQuery.nTypeId == sub_00000001407CC210())
    {
        Manager_1407C9470 pfnManager = pAny->pfnManager;
        pValue = pfnManager(4, pAny, nullptr);
    }
    return pValue;
}

// Gets the held value when its type matches and passes it on with the three arguments.
// 0x00000001407C9470
void sub_00000001407C9470(Any_1407C9470* pAny, void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140177610((D2EventDispatcher*)(Cast_1407C9470(pAny)), pArg1, (const int*)pArg2, (const int*)pArg3);
}
