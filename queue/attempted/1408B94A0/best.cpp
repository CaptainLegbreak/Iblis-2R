// Gets the value held by a type-erased holder as the descriptor's type: directly when the held type is that type,
// otherwise through the conversion found in the held type's list of base types; null when neither applies.
struct StringView_1408B94A0
{
    const char* szData;
    unsigned long long nLength;

    StringView_1408B94A0() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1408B94A0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408B94A0 tName;     // 0x08

    TypeInfo_1408B94A0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408B94A0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_1408B94A0() : nIndex(0), nId(0) {}
};

int sub_00000001408B53A0();   // 0x00000001408B53A0

inline TypeInfo_1408B94A0 HeldType_1408B94A0()
{
    const unsigned int nIndex = sub_00000001408B53A0();
    const unsigned int nId = sub_00000001408B53A0();
    return TypeInfo_1408B94A0(nIndex, nId, StringView_1408B94A0());
}

struct Object_1408B94A0
{
    TypeInfo_1408B94A0 typeInfo;            // 0x00
};
Object_1408B94A0* sub_000000014088A0B0();   // 0x000000014088A0B0

struct Info_140548C50;
struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
    void* (*pfnConvert)(void* pValue);          // 0x18
};
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

inline Link_140548C50* FindBase_1408B94A0(TypeInfo_1408B94A0 tTarget, Info_140548C50* pInfo)
{
    return sub_0000000140548C50((Info_140548C50*)&tTarget, pInfo);
}

struct Holder_1408B94A0;
typedef void* (*Manager_1408B94A0)(int nOp, Holder_1408B94A0* pSelf, void* pDst);

struct Holder_1408B94A0
{
    Manager_1408B94A0 pfnManager;               // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_140548C50* pType;                      // 0x20

    void* Get()
    {
        Manager_1408B94A0 pfn = pfnManager;
        return pfn(4, this, nullptr);
    }
};

// 0x00000001408B94A0
void* sub_00000001408B94A0(Holder_1408B94A0* pHolder)
{
    if (!pHolder->pType)
        return nullptr;
    TypeInfo_1408B94A0 tTarget = sub_000000014088A0B0()->typeInfo;
    if (((TypeInfo_1408B94A0*)pHolder->pType)->nId == tTarget.nId)
    {
        void* pResult = nullptr;
        TypeInfo_1408B94A0 tHeld;
        pHolder->pfnManager(8, pHolder, &tHeld);
        if (tHeld.nId == HeldType_1408B94A0().nId)
            pResult = pHolder->Get();
        return pResult;
    }
    Link_140548C50* pLink = FindBase_1408B94A0(tTarget, pHolder->pType);
    if (!pLink)
        return nullptr;
    void* (*pfnConvert)(void* pValue) = pLink->pfnConvert;
    return pfnConvert(pHolder->Get());
}
