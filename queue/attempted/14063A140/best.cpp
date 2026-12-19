// Gets the value held by a type-erased holder as the descriptor's type: directly when the held type is that type,
// otherwise through the conversion found in the held type's list of base types; null when neither applies.
struct StringView_14063A140
{
    const char* szData;
    unsigned long long nLength;

    StringView_14063A140() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_14063A140
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14063A140 tName;     // 0x08

    TypeInfo_14063A140(unsigned int nIndexIn, unsigned int nIdIn, StringView_14063A140 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_14063A140() : nIndex(0), nId(0) {}
};

int sub_0000000140638430();   // 0x0000000140638430

inline TypeInfo_14063A140 HeldType_14063A140()
{
    const unsigned int nIndex = sub_0000000140638430();
    const unsigned int nId = sub_0000000140638430();
    return TypeInfo_14063A140(nIndex, nId, StringView_14063A140());
}

struct Object_14063A140
{
    TypeInfo_14063A140 typeInfo;            // 0x00
};
Object_14063A140* sub_0000000140629B70();   // 0x0000000140629B70

struct Info_1405EDE80;
struct Link_1405EDE80
{
    void* pUnk00;                               // 0x00
    Link_1405EDE80* pNext;                      // 0x08
    Info_1405EDE80* (*pfnGetInfo)();            // 0x10
    void* (*pfnConvert)(void* pValue);          // 0x18
};
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

inline Link_1405EDE80* FindBase_14063A140(TypeInfo_14063A140 tTarget, Info_1405EDE80* pInfo)
{
    return sub_00000001405EDE80((Info_1405EDE80*)&tTarget, pInfo);
}

struct Holder_14063A140;
typedef void* (*Manager_14063A140)(int nOp, Holder_14063A140* pSelf, void* pDst);

struct Holder_14063A140
{
    Manager_14063A140 pfnManager;               // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_1405EDE80* pType;                      // 0x20

    void* Get()
    {
        Manager_14063A140 pfn = pfnManager;
        return pfn(4, this, nullptr);
    }
};

// 0x000000014063A140
void* sub_000000014063A140(Holder_14063A140* pHolder)
{
    if (!pHolder->pType)
        return nullptr;
    TypeInfo_14063A140 tTarget = sub_0000000140629B70()->typeInfo;
    if (((TypeInfo_14063A140*)pHolder->pType)->nId == tTarget.nId)
    {
        void* pResult = nullptr;
        TypeInfo_14063A140 tHeld;
        pHolder->pfnManager(8, pHolder, &tHeld);
        if (tHeld.nId == HeldType_14063A140().nId)
            pResult = pHolder->Get();
        return pResult;
    }
    Link_1405EDE80* pLink = FindBase_14063A140(tTarget, pHolder->pType);
    if (!pLink)
        return nullptr;
    void* (*pfnConvert)(void* pValue) = pLink->pfnConvert;
    return pfnConvert(pHolder->Get());
}
