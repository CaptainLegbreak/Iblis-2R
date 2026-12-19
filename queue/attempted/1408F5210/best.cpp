// Gets the value held by a type-erased holder as the descriptor's type: directly when the held type is that type,
// otherwise through the conversion found in the held type's list of base types; null when neither applies.
struct StringView_1408F5210
{
    const char* szData;
    unsigned long long nLength;

    StringView_1408F5210() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1408F5210
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408F5210 tName;     // 0x08

    TypeInfo_1408F5210(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408F5210 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_1408F5210() : nIndex(0), nId(0) {}
};

int sub_00000001408F42F0();   // 0x00000001408F42F0

inline TypeInfo_1408F5210 HeldType_1408F5210()
{
    const unsigned int nIndex = sub_00000001408F42F0();
    const unsigned int nId = sub_00000001408F42F0();
    return TypeInfo_1408F5210(nIndex, nId, StringView_1408F5210());
}

struct Object_1408F5210
{
    TypeInfo_1408F5210 typeInfo;            // 0x00
};
Object_1408F5210* sub_00000001408E7240();   // 0x00000001408E7240

struct Info_1405EDE80;
struct Link_1405EDE80
{
    void* pUnk00;                               // 0x00
    Link_1405EDE80* pNext;                      // 0x08
    Info_1405EDE80* (*pfnGetInfo)();            // 0x10
    void* (*pfnConvert)(void* pValue);          // 0x18
};
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

inline Link_1405EDE80* FindBase_1408F5210(TypeInfo_1408F5210 tTarget, Info_1405EDE80* pInfo)
{
    return sub_00000001405EDE80((Info_1405EDE80*)&tTarget, pInfo);
}

struct Holder_1408F5210;
typedef void* (*Manager_1408F5210)(int nOp, Holder_1408F5210* pSelf, void* pDst);

struct Holder_1408F5210
{
    Manager_1408F5210 pfnManager;               // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_1405EDE80* pType;                      // 0x20

    void* Get()
    {
        Manager_1408F5210 pfn = pfnManager;
        return pfn(4, this, nullptr);
    }
};

// 0x00000001408F5210
void* sub_00000001408F5210(Holder_1408F5210* pHolder)
{
    if (!pHolder->pType)
        return nullptr;
    TypeInfo_1408F5210 tTarget = sub_00000001408E7240()->typeInfo;
    if (((TypeInfo_1408F5210*)pHolder->pType)->nId == tTarget.nId)
    {
        void* pResult = nullptr;
        TypeInfo_1408F5210 tHeld;
        pHolder->pfnManager(8, pHolder, &tHeld);
        if (tHeld.nId == HeldType_1408F5210().nId)
            pResult = pHolder->Get();
        return pResult;
    }
    Link_1405EDE80* pLink = FindBase_1408F5210(tTarget, pHolder->pType);
    if (!pLink)
        return nullptr;
    void* (*pfnConvert)(void* pValue) = pLink->pfnConvert;
    return pfnConvert(pHolder->Get());
}
