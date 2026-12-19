// Gets the value held by a type-erased holder as the descriptor's type: directly when the held type is that type,
// otherwise through the conversion found in the held type's list of base types; null when neither applies.
struct StringView_1406F7410
{
    const char* szData;
    unsigned long long nLength;

    StringView_1406F7410() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1406F7410
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406F7410 tName;     // 0x08

    TypeInfo_1406F7410(unsigned int nIndexIn, unsigned int nIdIn, StringView_1406F7410 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_1406F7410() : nIndex(0), nId(0) {}
};

int sub_000000014059C250();   // 0x000000014059C250

inline TypeInfo_1406F7410 HeldType_1406F7410()
{
    const unsigned int nIndex = sub_000000014059C250();
    const unsigned int nId = sub_000000014059C250();
    return TypeInfo_1406F7410(nIndex, nId, StringView_1406F7410());
}

struct Object_1406F7410
{
    TypeInfo_1406F7410 typeInfo;            // 0x00
};
Object_1406F7410* sub_00000001406E7640();   // 0x00000001406E7640

struct Info_1405EDE80;
struct Link_1405EDE80
{
    void* pUnk00;                               // 0x00
    Link_1405EDE80* pNext;                      // 0x08
    Info_1405EDE80* (*pfnGetInfo)();            // 0x10
    void* (*pfnConvert)(void* pValue);          // 0x18
};
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

inline Link_1405EDE80* FindBase_1406F7410(TypeInfo_1406F7410 tTarget, Info_1405EDE80* pInfo)
{
    return sub_00000001405EDE80((Info_1405EDE80*)&tTarget, pInfo);
}

struct Holder_1406F7410;
typedef void* (*Manager_1406F7410)(int nOp, Holder_1406F7410* pSelf, void* pDst);

struct Holder_1406F7410
{
    Manager_1406F7410 pfnManager;               // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_1405EDE80* pType;                      // 0x20

    void* Get()
    {
        Manager_1406F7410 pfn = pfnManager;
        return pfn(5, this, nullptr);
    }
};

// 0x00000001406F7410
void* sub_00000001406F7410(Holder_1406F7410* pHolder)
{
    if (!pHolder->pType)
        return nullptr;
    TypeInfo_1406F7410 tTarget = sub_00000001406E7640()->typeInfo;
    if (((TypeInfo_1406F7410*)pHolder->pType)->nId == tTarget.nId)
    {
        void* pResult = nullptr;
        TypeInfo_1406F7410 tHeld;
        pHolder->pfnManager(8, pHolder, &tHeld);
        if (tHeld.nId == HeldType_1406F7410().nId)
            pResult = pHolder->Get();
        return pResult;
    }
    Link_1405EDE80* pLink = FindBase_1406F7410(tTarget, pHolder->pType);
    if (!pLink)
        return nullptr;
    void* (*pfnConvert)(void* pValue) = pLink->pfnConvert;
    return pfnConvert(pHolder->Get());
}
