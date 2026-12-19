// iblis: std:c++17
struct StringView_1405794B0
{
    const char* szData;
    unsigned long long nLength;
    StringView_1405794B0() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1405794B0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405794B0 tName;     // 0x08

    TypeInfo_1405794B0() : nIndex(0), nId(0) {}
    TypeInfo_1405794B0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405794B0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_00000001406383D0();   // 0x00000001406383D0

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_1405794B0 GetTypeInfo_1405794B0()
{
    const unsigned int nIndex = sub_00000001406383D0();
    const unsigned int nId = sub_00000001406383D0();
    return TypeInfo_1405794B0(nIndex, nId, StringView_1405794B0());
}

struct Object_1405794B0
{
    TypeInfo_1405794B0 typeInfo;            // 0x00
};
Object_1405794B0* sub_0000000140629D90();   // 0x0000000140629D90

typedef void* (*Convert_140548C50)(void* pValue);

struct Link_140548C50
{
    void* pUnk00;                           // 0x00
    Link_140548C50* pNext;                  // 0x08
    void* pfnGetInfo;                       // 0x10
    Convert_140548C50 pfnConvert;           // 0x18
};

Link_140548C50* sub_00000001405EDE80(TypeInfo_1405794B0 tTarget, const TypeInfo_1405794B0* pInfo);   // 0x00000001405EDE80
// iblis: differs the target is passed by value here (the same code: a copy passed by address)

struct Any_14063CA50;
typedef void* (*Manager_14063CA50)(int nOp, Any_14063CA50* pAny, void* pData);

struct Any_14063CA50
{
    Manager_14063CA50 pfnManager;           // 0x00
    char unk0x08[0x20 - 0x08];
    const TypeInfo_1405794B0* pType;        // 0x20
};

// Returns the held value as the type described by sub_0000000140629D90, converting it when the held type is a
// different one that converts to it; null when the object is empty or the type doesn't convert.
// 0x000000014063CA50
void* sub_000000014063CA50(Any_14063CA50* pAny)
{
    if (!pAny->pType)
        return nullptr;

    TypeInfo_1405794B0 tTarget = sub_0000000140629D90()->typeInfo;
    if (pAny->pType->nId == tTarget.nId)
    {
        void* pValue = nullptr;
        TypeInfo_1405794B0 tHeld;
        pAny->pfnManager(8, pAny, &tHeld);
        if (tHeld.nId == GetTypeInfo_1405794B0().nId)
            pValue = pAny->pfnManager(5, pAny, nullptr);
        return pValue;
    }

    Link_140548C50* pLink = sub_00000001405EDE80(tTarget, pAny->pType);
    if (!pLink)
        return nullptr;
    return pLink->pfnConvert(pAny->pfnManager(5, pAny, nullptr));
}
