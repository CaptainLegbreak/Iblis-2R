// Gets the value held by a type-erased holder as the descriptor's type: directly when the held type is that type,
// otherwise through the conversion found in the held type's list of base types; null when neither applies.
struct StringView_140639DD0
{
    const char* szData;
    unsigned long long nLength;

    StringView_140639DD0() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_140639DD0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140639DD0 tName;     // 0x08

    TypeInfo_140639DD0(unsigned int nIndexIn, unsigned int nIdIn, StringView_140639DD0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_140639DD0() : nIndex(0), nId(0) {}
};

int sub_0000000140638370();   // 0x0000000140638370

inline TypeInfo_140639DD0 HeldType_140639DD0()
{
    const unsigned int nIndex = sub_0000000140638370();
    const unsigned int nId = sub_0000000140638370();
    return TypeInfo_140639DD0(nIndex, nId, StringView_140639DD0());
}

struct Object_140639DD0
{
    TypeInfo_140639DD0 typeInfo;            // 0x00
};
Object_140639DD0* sub_0000000140629EA0();   // 0x0000000140629EA0

struct Info_140548C50;
struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
    void* (*pfnConvert)(void* pValue);          // 0x18
};
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

inline Link_140548C50* FindBase_140639DD0(TypeInfo_140639DD0 tTarget, Info_140548C50* pInfo)
{
    return sub_0000000140548C50((Info_140548C50*)&tTarget, pInfo);
}

struct Holder_140639DD0;
typedef void* (*Manager_140639DD0)(int nOp, Holder_140639DD0* pSelf, void* pDst);

struct Holder_140639DD0
{
    Manager_140639DD0 pfnManager;               // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_140548C50* pType;                      // 0x20

    void* Get()
    {
        Manager_140639DD0 pfn = pfnManager;
        return pfn(4, this, nullptr);
    }
};

// 0x0000000140639DD0
void* sub_0000000140639DD0(Holder_140639DD0* pHolder)
{
    if (!pHolder->pType)
        return nullptr;
    TypeInfo_140639DD0 tTarget = sub_0000000140629EA0()->typeInfo;
    if (((TypeInfo_140639DD0*)pHolder->pType)->nId == tTarget.nId)
    {
        void* pResult = nullptr;
        TypeInfo_140639DD0 tHeld;
        pHolder->pfnManager(8, pHolder, &tHeld);
        if (tHeld.nId == HeldType_140639DD0().nId)
            pResult = pHolder->Get();
        return pResult;
    }
    Link_140548C50* pLink = FindBase_140639DD0(tTarget, pHolder->pType);
    if (!pLink)
        return nullptr;
    void* (*pfnConvert)(void* pValue) = pLink->pfnConvert;
    return pfnConvert(pHolder->Get());
}
