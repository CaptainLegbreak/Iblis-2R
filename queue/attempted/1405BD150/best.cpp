// Gets the value held by a type-erased holder as the descriptor's type: directly when the held type is that type,
// otherwise through the conversion found in the held type's list of base types; null when neither applies.
struct StringView_1405BD150
{
    const char* szData;
    unsigned long long nLength;

    StringView_1405BD150() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1405BD150
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405BD150 tName;     // 0x08

    TypeInfo_1405BD150(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405BD150 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_1405BD150() : nIndex(0), nId(0) {}
};

int sub_0000000140599E50();   // 0x0000000140599E50

inline TypeInfo_1405BD150 HeldType_1405BD150()
{
    const unsigned int nIndex = sub_0000000140599E50();
    const unsigned int nId = sub_0000000140599E50();
    return TypeInfo_1405BD150(nIndex, nId, StringView_1405BD150());
}

struct Object_1405BD150
{
    TypeInfo_1405BD150 typeInfo;            // 0x00
};
Object_1405BD150* sub_00000001405795C0();   // 0x00000001405795C0

struct Info_140548C50;
struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
    void* (*pfnConvert)(void* pValue);          // 0x18
};
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

inline Link_140548C50* FindBase_1405BD150(TypeInfo_1405BD150 tTarget, Info_140548C50* pInfo)
{
    return sub_0000000140548C50((Info_140548C50*)&tTarget, pInfo);
}

struct Holder_1405BD150;
typedef void* (*Manager_1405BD150)(int nOp, Holder_1405BD150* pSelf, void* pDst);

struct Holder_1405BD150
{
    Manager_1405BD150 pfnManager;               // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_140548C50* pType;                      // 0x20

    void* Get()
    {
        Manager_1405BD150 pfn = pfnManager;
        return pfn(5, this, nullptr);
    }
};

// 0x00000001405BD150
void* sub_00000001405BD150(Holder_1405BD150* pHolder)
{
    if (!pHolder->pType)
        return nullptr;
    TypeInfo_1405BD150 tTarget = sub_00000001405795C0()->typeInfo;
    if (((TypeInfo_1405BD150*)pHolder->pType)->nId == tTarget.nId)
    {
        void* pResult = nullptr;
        TypeInfo_1405BD150 tHeld;
        pHolder->pfnManager(8, pHolder, &tHeld);
        if (tHeld.nId == HeldType_1405BD150().nId)
            pResult = pHolder->Get();
        return pResult;
    }
    Link_140548C50* pLink = FindBase_1405BD150(tTarget, pHolder->pType);
    if (!pLink)
        return nullptr;
    void* (*pfnConvert)(void* pValue) = pLink->pfnConvert;
    return pfnConvert(pHolder->Get());
}
