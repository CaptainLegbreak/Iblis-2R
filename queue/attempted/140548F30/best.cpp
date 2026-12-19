// Gets the value held by a type-erased holder as the descriptor's type: directly when the held type is that type,
// otherwise through the conversion found in the held type's list of base types; null when neither applies.
struct StringView_140548F30
{
    const char* szData;
    unsigned long long nLength;

    StringView_140548F30() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_140548F30
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140548F30 tName;     // 0x08

    TypeInfo_140548F30(unsigned int nIndexIn, unsigned int nIdIn, StringView_140548F30 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_140548F30() : nIndex(0), nId(0) {}
};

int sub_00000001405483C0();   // 0x00000001405483C0

inline TypeInfo_140548F30 HeldType_140548F30()
{
    const unsigned int nIndex = sub_00000001405483C0();
    const unsigned int nId = sub_00000001405483C0();
    return TypeInfo_140548F30(nIndex, nId, StringView_140548F30());
}

struct Object_140548F30
{
    TypeInfo_140548F30 typeInfo;            // 0x00
};
Object_140548F30* sub_00000001405450C0();   // 0x00000001405450C0

struct Info_140548C50;
struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
    void* (*pfnConvert)(void* pValue);          // 0x18
};
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

inline Link_140548C50* FindBase_140548F30(TypeInfo_140548F30 tTarget, Info_140548C50* pInfo)
{
    return sub_0000000140548C50((Info_140548C50*)&tTarget, pInfo);
}

struct Holder_140548F30;
typedef void* (*Manager_140548F30)(int nOp, Holder_140548F30* pSelf, void* pDst);

struct Holder_140548F30
{
    Manager_140548F30 pfnManager;               // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_140548C50* pType;                      // 0x20

    void* Get()
    {
        Manager_140548F30 pfn = pfnManager;
        return pfn(5, this, nullptr);
    }
};

// 0x0000000140548F30
void* sub_0000000140548F30(Holder_140548F30* pHolder)
{
    if (!pHolder->pType)
        return nullptr;
    TypeInfo_140548F30 tTarget = sub_00000001405450C0()->typeInfo;
    if (((TypeInfo_140548F30*)pHolder->pType)->nId == tTarget.nId)
    {
        void* pResult = nullptr;
        TypeInfo_140548F30 tHeld;
        pHolder->pfnManager(8, pHolder, &tHeld);
        if (tHeld.nId == HeldType_140548F30().nId)
            pResult = pHolder->Get();
        return pResult;
    }
    Link_140548C50* pLink = FindBase_140548F30(tTarget, pHolder->pType);
    if (!pLink)
        return nullptr;
    void* (*pfnConvert)(void* pValue) = pLink->pfnConvert;
    return pfnConvert(pHolder->Get());
}
