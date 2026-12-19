struct StringView_140629EA0
{
    const char* szData;
    unsigned long long nLength;

    StringView_140629EA0() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_140629EA0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140629EA0 tName;     // 0x08

    TypeInfo_140629EA0(unsigned int nIndexIn, unsigned int nIdIn, StringView_140629EA0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_140629EA0() : nIndex(0), nId(0) {}
};



// Only the leading type info of the descriptor is read here.
struct Object_140629EA0
{
    TypeInfo_140629EA0 typeInfo;    // 0x00
};
Object_140629EA0* sub_0000000140629EA0();   // 0x0000000140629EA0

int sub_0000000140638370();   // 0x0000000140638370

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
struct CastLink_140639FB0 : Link_1405EDE80
{
    void* (*pfnCast)(void* pObject);            // 0x18
};

// Finds the base link that leads to the wanted type below pInfo.
inline Link_1405EDE80* FindBase_140639FB0(TypeInfo_140629EA0 tWanted, Info_1405EDE80* pInfo)
{
    return sub_00000001405EDE80((Info_1405EDE80*)&tWanted, pInfo);
}

struct Any_140639FB0;
typedef void* (*Manage_140639FB0)(int nOp, Any_140639FB0* pAny, void* pArg);

// A type-erased value: its manager function and the descriptor of the type it holds.
struct Any_140639FB0
{
    Manage_140639FB0 pfnManage;                 // 0x00
    char pad08[0x18];
    Info_1405EDE80* pInfo;                      // 0x20
};

// Asks the manager for a pointer to the held value.
inline void* GetData_140639FB0(Any_140639FB0* pAny)
{
    Manage_140639FB0 pfnManage = pAny->pfnManage;
    return pfnManage(5, pAny, nullptr);
}

// Returns the held value as the type described by sub_140629EA0, directly or through a base cast; null if it is neither.
// 0x0000000140639FB0
void* sub_0000000140639FB0(Any_140639FB0* pAny)
{
    if (!pAny->pInfo)
        return nullptr;
    TypeInfo_140629EA0 tWanted = sub_0000000140629EA0()->typeInfo;
    if (pAny->pInfo->nId == (int)tWanted.nId)
    {
        void* pResult = nullptr;
        TypeInfo_140629EA0 tHeld;
        pAny->pfnManage(8, pAny, &tHeld);
        sub_0000000140638370();
        if (tHeld.nId == (unsigned int)sub_0000000140638370())
            pResult = GetData_140639FB0(pAny);
        return pResult;
    }
    CastLink_140639FB0* pLink = (CastLink_140639FB0*)FindBase_140639FB0(tWanted, pAny->pInfo);
    if (!pLink)
        return nullptr;
    void* (*pfnCast)(void*) = pLink->pfnCast;
    return pfnCast(GetData_140639FB0(pAny));
}
