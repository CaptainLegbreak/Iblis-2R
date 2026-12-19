struct StringView_140889A50
{
    const char* szData;
    unsigned long long nLength;

    StringView_140889A50() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_140889A50
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140889A50 tName;     // 0x08

    TypeInfo_140889A50(unsigned int nIndexIn, unsigned int nIdIn, StringView_140889A50 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_140889A50() : nIndex(0), nId(0) {}
};



// Only the leading type info of the descriptor is read here.
struct Object_140889A50
{
    TypeInfo_140889A50 typeInfo;    // 0x00
};
Object_140889A50* sub_0000000140889A50();   // 0x0000000140889A50

int sub_000000014053D6E0();   // 0x000000014053D6E0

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
struct CastLink_1408BA3B0 : Link_140548C50
{
    void* (*pfnCast)(void* pObject);            // 0x18
};

// Finds the base link that leads to the wanted type below pInfo.
inline Link_140548C50* FindBase_1408BA3B0(TypeInfo_140889A50 tWanted, Info_140548C50* pInfo)
{
    return sub_0000000140548C50((Info_140548C50*)&tWanted, pInfo);
}

struct Any_1408BA3B0;
typedef void* (*Manage_1408BA3B0)(int nOp, Any_1408BA3B0* pAny, void* pArg);

// A type-erased value: its manager function and the descriptor of the type it holds.
struct Any_1408BA3B0
{
    Manage_1408BA3B0 pfnManage;                 // 0x00
    char pad08[0x18];
    Info_140548C50* pInfo;                      // 0x20
};

// Asks the manager for a pointer to the held value.
inline void* GetData_1408BA3B0(Any_1408BA3B0* pAny)
{
    Manage_1408BA3B0 pfnManage = pAny->pfnManage;
    return pfnManage(5, pAny, nullptr);
}

// Returns the held value as the type described by sub_140889A50, directly or through a base cast; null if it is neither.
// 0x00000001408BA3B0
void* sub_00000001408BA3B0(Any_1408BA3B0* pAny)
{
    if (!pAny->pInfo)
        return nullptr;
    TypeInfo_140889A50 tWanted = sub_0000000140889A50()->typeInfo;
    if (pAny->pInfo->nId == (int)tWanted.nId)
    {
        void* pResult = nullptr;
        TypeInfo_140889A50 tHeld;
        pAny->pfnManage(8, pAny, &tHeld);
        sub_000000014053D6E0();
        if (tHeld.nId == (unsigned int)sub_000000014053D6E0())
            pResult = GetData_1408BA3B0(pAny);
        return pResult;
    }
    CastLink_1408BA3B0* pLink = (CastLink_1408BA3B0*)FindBase_1408BA3B0(tWanted, pAny->pInfo);
    if (!pLink)
        return nullptr;
    void* (*pfnCast)(void*) = pLink->pfnCast;
    return pfnCast(GetData_1408BA3B0(pAny));
}
