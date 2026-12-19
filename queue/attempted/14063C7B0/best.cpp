struct StringView_14062A830
{
    const char* szData;
    unsigned long long nLength;

    StringView_14062A830() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_14062A830
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14062A830 tName;     // 0x08

    TypeInfo_14062A830(unsigned int nIndexIn, unsigned int nIdIn, StringView_14062A830 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_14062A830() : nIndex(0), nId(0) {}
};



// Only the leading type info of the descriptor is read here.
struct Object_14062A830
{
    TypeInfo_14062A830 typeInfo;    // 0x00
};
Object_14062A830* sub_000000014062A830();   // 0x000000014062A830

int sub_00000001406380D0();   // 0x00000001406380D0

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
struct CastLink_14063C7B0 : Link_1405EDE80
{
    void* (*pfnCast)(void* pObject);            // 0x18
};

// Finds the base link that leads to the wanted type below pInfo.
inline Link_1405EDE80* FindBase_14063C7B0(TypeInfo_14062A830 tWanted, Info_1405EDE80* pInfo)
{
    return sub_00000001405EDE80((Info_1405EDE80*)&tWanted, pInfo);
}

struct Any_14063C7B0;
typedef void* (*Manage_14063C7B0)(int nOp, Any_14063C7B0* pAny, void* pArg);

// A type-erased value: its manager function and the descriptor of the type it holds.
struct Any_14063C7B0
{
    Manage_14063C7B0 pfnManage;                 // 0x00
    char pad08[0x18];
    Info_1405EDE80* pInfo;                      // 0x20
};

// Asks the manager for a pointer to the held value.
inline void* GetData_14063C7B0(Any_14063C7B0* pAny)
{
    Manage_14063C7B0 pfnManage = pAny->pfnManage;
    return pfnManage(5, pAny, nullptr);
}

// Returns the held value as the type described by sub_14062A830, directly or through a base cast; null if it is neither.
// 0x000000014063C7B0
void* sub_000000014063C7B0(Any_14063C7B0* pAny)
{
    if (!pAny->pInfo)
        return nullptr;
    TypeInfo_14062A830 tWanted = sub_000000014062A830()->typeInfo;
    if (pAny->pInfo->nId == (int)tWanted.nId)
    {
        void* pResult = nullptr;
        TypeInfo_14062A830 tHeld;
        pAny->pfnManage(8, pAny, &tHeld);
        sub_00000001406380D0();
        if (tHeld.nId == (unsigned int)sub_00000001406380D0())
            pResult = GetData_14063C7B0(pAny);
        return pResult;
    }
    CastLink_14063C7B0* pLink = (CastLink_14063C7B0*)FindBase_14063C7B0(tWanted, pAny->pInfo);
    if (!pLink)
        return nullptr;
    void* (*pfnCast)(void*) = pLink->pfnCast;
    return pfnCast(GetData_14063C7B0(pAny));
}
