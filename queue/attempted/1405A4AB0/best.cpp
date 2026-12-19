struct StringView_140578D40
{
    const char* szData;
    unsigned long long nLength;

    StringView_140578D40() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_140578D40
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140578D40 tName;     // 0x08

    TypeInfo_140578D40(unsigned int nIndexIn, unsigned int nIdIn, StringView_140578D40 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_140578D40() : nIndex(0), nId(0) {}
};



// Only the leading type info of the descriptor is read here.
struct Object_140578D40
{
    TypeInfo_140578D40 typeInfo;    // 0x00
};
Object_140578D40* sub_0000000140578D40();   // 0x0000000140578D40

int sub_0000000140599F10();   // 0x0000000140599F10

struct Info_140548C50;
struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
};
struct Info_140548C50
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_140548C50* pChildren;                  // 0x68
};
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link also carries the function that turns a pointer to the derived object into one to the base.
struct CastLink_1405A4AB0 : Link_140548C50
{
    void* (*pfnCast)(void* pObject);            // 0x18
};

// Finds the base link that leads to the wanted type below pInfo.
inline Link_140548C50* FindBase_1405A4AB0(TypeInfo_140578D40 tWanted, Info_140548C50* pInfo)
{
    return sub_0000000140548C50((Info_140548C50*)&tWanted, pInfo);
}

struct Any_1405A4AB0;
typedef void* (*Manage_1405A4AB0)(int nOp, Any_1405A4AB0* pAny, void* pArg);

// A type-erased value: its manager function and the descriptor of the type it holds.
struct Any_1405A4AB0
{
    Manage_1405A4AB0 pfnManage;                 // 0x00
    char pad08[0x18];
    Info_140548C50* pInfo;                      // 0x20
};

// Asks the manager for a pointer to the held value.
inline void* GetData_1405A4AB0(Any_1405A4AB0* pAny)
{
    Manage_1405A4AB0 pfnManage = pAny->pfnManage;
    return pfnManage(4, pAny, nullptr);
}

// Returns the held value as the type described by sub_140578D40, directly or through a base cast; null if it is neither.
// 0x00000001405A4AB0
void* sub_00000001405A4AB0(Any_1405A4AB0* pAny)
{
    if (!pAny->pInfo)
        return nullptr;
    TypeInfo_140578D40 tWanted = sub_0000000140578D40()->typeInfo;
    if (pAny->pInfo->nId == (int)tWanted.nId)
    {
        void* pResult = nullptr;
        TypeInfo_140578D40 tHeld;
        pAny->pfnManage(8, pAny, &tHeld);
        sub_0000000140599F10();
        if (tHeld.nId == (unsigned int)sub_0000000140599F10())
            pResult = GetData_1405A4AB0(pAny);
        return pResult;
    }
    CastLink_1405A4AB0* pLink = (CastLink_1405A4AB0*)FindBase_1405A4AB0(tWanted, pAny->pInfo);
    if (!pLink)
        return nullptr;
    void* (*pfnCast)(void*) = pLink->pfnCast;
    return pfnCast(GetData_1405A4AB0(pAny));
}
