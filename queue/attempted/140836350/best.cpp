// Gets the value held by a type-erased holder as the descriptor's type: directly when the held type is that type,
// otherwise through the conversion found in the held type's list of base types; null when neither applies.
struct StringView_140836350
{
    const char* szData;
    unsigned long long nLength;

    StringView_140836350() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_140836350
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140836350 tName;     // 0x08

    TypeInfo_140836350(unsigned int nIndexIn, unsigned int nIdIn, StringView_140836350 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_140836350() : nIndex(0), nId(0) {}
};

int sub_0000000140706300();   // 0x0000000140706300

inline TypeInfo_140836350 HeldType_140836350()
{
    const unsigned int nIndex = sub_0000000140706300();
    const unsigned int nId = sub_0000000140706300();
    return TypeInfo_140836350(nIndex, nId, StringView_140836350());
}

struct Object_140836350
{
    TypeInfo_140836350 typeInfo;            // 0x00
};
Object_140836350* sub_000000014082CC40();   // 0x000000014082CC40

struct Info_140548C50;
struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
    void* (*pfnConvert)(void* pValue);          // 0x18
};
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

inline Link_140548C50* FindBase_140836350(TypeInfo_140836350 tTarget, Info_140548C50* pInfo)
{
    return sub_0000000140548C50((Info_140548C50*)&tTarget, pInfo);
}

struct Holder_140836350;
typedef void* (*Manager_140836350)(int nOp, Holder_140836350* pSelf, void* pDst);

struct Holder_140836350
{
    Manager_140836350 pfnManager;               // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_140548C50* pType;                      // 0x20

    void* Get()
    {
        Manager_140836350 pfn = pfnManager;
        return pfn(4, this, nullptr);
    }
};

// 0x0000000140836350
void* sub_0000000140836350(Holder_140836350* pHolder)
{
    if (!pHolder->pType)
        return nullptr;
    TypeInfo_140836350 tTarget = sub_000000014082CC40()->typeInfo;
    if (((TypeInfo_140836350*)pHolder->pType)->nId == tTarget.nId)
    {
        void* pResult = nullptr;
        TypeInfo_140836350 tHeld;
        pHolder->pfnManager(8, pHolder, &tHeld);
        if (tHeld.nId == HeldType_140836350().nId)
            pResult = pHolder->Get();
        return pResult;
    }
    Link_140548C50* pLink = FindBase_140836350(tTarget, pHolder->pType);
    if (!pLink)
        return nullptr;
    void* (*pfnConvert)(void* pValue) = pLink->pfnConvert;
    return pfnConvert(pHolder->Get());
}
