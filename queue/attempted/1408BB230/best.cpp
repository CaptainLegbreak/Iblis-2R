// Gets the value held by a type-erased holder as the descriptor's type: directly when the held type is that type,
// otherwise through the conversion found in the held type's list of base types; null when neither applies.
struct StringView_1408B4D50
{
    const char* szData;
    unsigned long long nLength;

    StringView_1408B4D50() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1408B4D50
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408B4D50 tName;     // 0x08

    TypeInfo_1408B4D50(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408B4D50 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    TypeInfo_1408B4D50() : nIndex(0), nId(0) {}
};

extern int g_0000000141F6C978;   // 0x0000000141F6C978
int sub_00000001408B55E0();   // 0x00000001408B55E0

inline TypeInfo_1408B4D50 sub_00000001408B4D50()
{
    static int s_nIndex = g_0000000141F6C978++;
    const unsigned int nIndex = s_nIndex;
    const unsigned int nId = sub_00000001408B55E0();
    return TypeInfo_1408B4D50(nIndex, nId, StringView_1408B4D50());
}

struct Object_140889400
{
    TypeInfo_1408B4D50 typeInfo;            // 0x00
};
Object_140889400* sub_0000000140889400();   // 0x0000000140889400

struct Info_140548C50;
struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
    void* (*pfnConvert)(void* pValue);          // 0x18
};
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

inline Link_140548C50* FindBase_1408BB230(TypeInfo_1408B4D50 tTarget, Info_140548C50* pInfo)
{
    return sub_0000000140548C50((Info_140548C50*)&tTarget, pInfo);
}

struct Holder_1408BB230;
typedef void* (*Manager_1408BB230)(int nOp, Holder_1408BB230* pSelf, void* pDst);

struct Holder_1408BB230
{
    Manager_1408BB230 pfnManager;               // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_140548C50* pType;                      // 0x20

    void* Get()
    {
        Manager_1408BB230 pfn = pfnManager;
        return pfn(5, this, nullptr);
    }
};

// 0x00000001408BB230
void* sub_00000001408BB230(Holder_1408BB230* pHolder)
{
    if (!pHolder->pType)
        return nullptr;
    TypeInfo_1408B4D50 tTarget = sub_0000000140889400()->typeInfo;
    if (((TypeInfo_1408B4D50*)pHolder->pType)->nId == tTarget.nId)
    {
        void* pResult = nullptr;
        TypeInfo_1408B4D50 tHeld;
        pHolder->pfnManager(8, pHolder, &tHeld);
        if (tHeld.nId == sub_00000001408B4D50().nId)
            pResult = pHolder->Get();
        return pResult;
    }
    Link_140548C50* pLink = FindBase_1408BB230(tTarget, pHolder->pType);
    if (!pLink)
        return nullptr;
    void* (*pfnConvert)(void* pValue) = pLink->pfnConvert;
    return pfnConvert(pHolder->Get());
}
