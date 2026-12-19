struct StringView_1406E6BA0
{
    const char* szData;
    unsigned long long nLength;

    StringView_1406E6BA0() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1406E6BA0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406E6BA0 tName;     // 0x08

    TypeInfo_1406E6BA0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1406E6BA0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_1406E6BA0() : nIndex(0), nId(0) {}
};



// Only the leading type info of the descriptor is read here.
struct Object_1406E6BA0
{
    TypeInfo_1406E6BA0 typeInfo;    // 0x00
};
Object_1406E6BA0* sub_00000001406E6BA0();   // 0x00000001406E6BA0

int sub_00000001401B2190();   // 0x00000001401B2190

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
struct CastLink_1406F84B0 : Link_1405EDE80
{
    void* (*pfnCast)(void* pObject);            // 0x18
};

// Finds the base link that leads to the wanted type below pInfo.
inline Link_1405EDE80* FindBase_1406F84B0(TypeInfo_1406E6BA0 tWanted, Info_1405EDE80* pInfo)
{
    return sub_00000001405EDE80((Info_1405EDE80*)&tWanted, pInfo);
}

struct Any_1406F84B0;
typedef void* (*Manage_1406F84B0)(int nOp, Any_1406F84B0* pAny, void* pArg);

// A type-erased value: its manager function and the descriptor of the type it holds.
struct Any_1406F84B0
{
    Manage_1406F84B0 pfnManage;                 // 0x00
    char pad08[0x18];
    Info_1405EDE80* pInfo;                      // 0x20
};

// Asks the manager for a pointer to the held value.
inline void* GetData_1406F84B0(Any_1406F84B0* pAny)
{
    Manage_1406F84B0 pfnManage = pAny->pfnManage;
    return pfnManage(5, pAny, nullptr);
}

// Returns the held value as the type described by sub_1406E6BA0, directly or through a base cast; null if it is neither.
// 0x00000001406F84B0
void* sub_00000001406F84B0(Any_1406F84B0* pAny)
{
    if (!pAny->pInfo)
        return nullptr;
    TypeInfo_1406E6BA0 tWanted = sub_00000001406E6BA0()->typeInfo;
    if (pAny->pInfo->nId == (int)tWanted.nId)
    {
        void* pResult = nullptr;
        TypeInfo_1406E6BA0 tHeld;
        pAny->pfnManage(8, pAny, &tHeld);
        sub_00000001401B2190();
        if (tHeld.nId == (unsigned int)sub_00000001401B2190())
            pResult = GetData_1406F84B0(pAny);
        return pResult;
    }
    CastLink_1406F84B0* pLink = (CastLink_1406F84B0*)FindBase_1406F84B0(tWanted, pAny->pInfo);
    if (!pLink)
        return nullptr;
    void* (*pfnCast)(void*) = pLink->pfnCast;
    return pfnCast(GetData_1406F84B0(pAny));
}
