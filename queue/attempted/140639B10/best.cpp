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

int sub_0000000140638250();   // 0x0000000140638250

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_1405794B0 GetTypeInfo_1405794B0()
{
    const unsigned int nIndex = sub_0000000140638250();
    const unsigned int nId = sub_0000000140638250();
    return TypeInfo_1405794B0(nIndex, nId, StringView_1405794B0());
}

struct Object_1405794B0
{
    TypeInfo_1405794B0 typeInfo;            // 0x00
};
Object_1405794B0* sub_000000014062A1D0();   // 0x000000014062A1D0

typedef void* (*Convert_140548C50)(void* pValue);

struct Link_140548C50
{
    void* pUnk00;                           // 0x00
    Link_140548C50* pNext;                  // 0x08
    void* pfnGetInfo;                       // 0x10
    Convert_140548C50 pfnConvert;           // 0x18
};

Link_140548C50* sub_0000000140548C50(TypeInfo_1405794B0 tTarget, const TypeInfo_1405794B0* pInfo);   // 0x0000000140548C50
// iblis: differs the target is passed by value here (the same code: a copy passed by address)

struct Any_140639B10;
typedef void* (*Manager_140639B10)(int nOp, Any_140639B10* pAny, void* pData);

struct Any_140639B10
{
    Manager_140639B10 pfnManager;           // 0x00
    char unk0x08[0x20 - 0x08];
    const TypeInfo_1405794B0* pType;        // 0x20
};

// Returns the held value as the type described by sub_000000014062A1D0, converting it when the held type is a
// different one that converts to it; null when the object is empty or the type doesn't convert.
// 0x0000000140639B10
void* sub_0000000140639B10(Any_140639B10* pAny)
{
    if (!pAny->pType)
        return nullptr;

    TypeInfo_1405794B0 tTarget = sub_000000014062A1D0()->typeInfo;
    if (pAny->pType->nId == tTarget.nId)
    {
        void* pValue = nullptr;
        TypeInfo_1405794B0 tHeld;
        pAny->pfnManager(8, pAny, &tHeld);
        if (tHeld.nId == GetTypeInfo_1405794B0().nId)
            pValue = pAny->pfnManager(4, pAny, nullptr);
        return pValue;
    }

    Link_140548C50* pLink = sub_0000000140548C50(tTarget, pAny->pType);
    if (!pLink)
        return nullptr;
    return pLink->pfnConvert(pAny->pfnManager(4, pAny, nullptr));
}
