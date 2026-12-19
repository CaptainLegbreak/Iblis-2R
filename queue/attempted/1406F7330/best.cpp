struct StringView_1406E7640
{
    const char* szData;
    unsigned long long nLength;

    StringView_1406E7640() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1406E7640
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406E7640 tName;     // 0x08

    TypeInfo_1406E7640(unsigned int nIndexIn, unsigned int nIdIn, StringView_1406E7640 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_1406E7640() : nIndex(0), nId(0) {}
};



// Only the leading type info of the descriptor is read here.
struct Object_1406E7640
{
    TypeInfo_1406E7640 typeInfo;    // 0x00
};
Object_1406E7640* sub_00000001406E7640();   // 0x00000001406E7640

int sub_000000014059C250();   // 0x000000014059C250

struct Info_1405EDE80;
struct Link_1405EDE80
{
    void* pUnk00;                               // 0x00
    Link_1405EDE80* pNext;                      // 0x08
    Info_1405EDE80* (*pfnGetInfo)();            // 0x10
};
struct Info_1405EDE80
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_1405EDE80* pChildren;                  // 0x68
};
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link also carries the function that turns a pointer to the derived object into one to the base.
struct CastLink_1406F7330 : Link_1405EDE80
{
    void* (*pfnCast)(void* pObject);            // 0x18
};

// Finds the base link that leads to the wanted type below pInfo.
inline Link_1405EDE80* FindBase_1406F7330(TypeInfo_1406E7640 tWanted, Info_1405EDE80* pInfo)
{
    return sub_00000001405EDE80((Info_1405EDE80*)&tWanted, pInfo);
}

struct Any_1406F7330;
typedef void* (*Manage_1406F7330)(int nOp, Any_1406F7330* pAny, void* pArg);

// A type-erased value: its manager function and the descriptor of the type it holds.
struct Any_1406F7330
{
    Manage_1406F7330 pfnManage;                 // 0x00
    char pad08[0x18];
    Info_1405EDE80* pInfo;                      // 0x20
};

// Asks the manager for a pointer to the held value.
inline void* GetData_1406F7330(Any_1406F7330* pAny)
{
    Manage_1406F7330 pfnManage = pAny->pfnManage;
    return pfnManage(5, pAny, nullptr);
}

// Returns the held value as the type described by sub_1406E7640, directly or through a base cast; null if it is neither.
// 0x00000001406F7330
void* sub_00000001406F7330(Any_1406F7330* pAny)
{
    if (!pAny->pInfo)
        return nullptr;
    TypeInfo_1406E7640 tWanted = sub_00000001406E7640()->typeInfo;
    if (pAny->pInfo->nId == (int)tWanted.nId)
    {
        void* pResult = nullptr;
        TypeInfo_1406E7640 tHeld;
        pAny->pfnManage(8, pAny, &tHeld);
        sub_000000014059C250();
        if (tHeld.nId == (unsigned int)sub_000000014059C250())
            pResult = GetData_1406F7330(pAny);
        return pResult;
    }
    CastLink_1406F7330* pLink = (CastLink_1406F7330*)FindBase_1406F7330(tWanted, pAny->pInfo);
    if (!pLink)
        return nullptr;
    void* (*pfnCast)(void*) = pLink->pfnCast;
    return pfnCast(GetData_1406F7330(pAny));
}
