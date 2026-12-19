// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_140629840
{
    const char* szData;
    unsigned long long nLength;

    StringView_140629840() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_140629840
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140629840 tName;     // 0x08

    TypeInfo_140629840(unsigned int nIndexIn, unsigned int nIdIn, StringView_140629840 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_0000000140638490();   // 0x0000000140638490

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_140629840 GetTypeInfo_140629840()
{
    const unsigned int nIndex = sub_0000000140638490();
    const unsigned int nId = sub_0000000140638490();
    return TypeInfo_140629840(nIndex, nId, StringView_140629840());
}
int sub_0000000140087430();   // 0x0000000140087430

struct Object_140629840;
Object_140629840* sub_0000000140629840();

typedef int (*Callback_140629840)();
typedef Object_140629840* (*Accessor_140629840)();

struct Object_140629840
{
    TypeInfo_140629840 typeInfo;            // 0x00
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    unsigned long long n30;                 // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    short n44;                              // 0x44
    unsigned long long n48;                 // 0x48
    Callback_140629840 pfn50;               // 0x50
    Accessor_140629840 pfn58;               // 0x58
    Accessor_140629840 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_140629840()
        : typeInfo(GetTypeInfo_140629840())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0x28;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0x0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140087430;
        pfn58 = sub_0000000140629840;
        pfn60 = sub_0000000140629840;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

Object_140629840* sub_0000000140629840();

struct Info_140548C50;
struct Any_14063A750;

typedef void* (*CastFn_14063A750)(void* pData);

struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
    CastFn_14063A750 pfnCast;                   // 0x18
};

struct Info_140548C50
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_140548C50* pChildren;                  // 0x68
};

Link_140548C50* sub_0000000140548C50(TypeInfo_140629840 tTarget, Info_140548C50* pInfo);   // 0x0000000140548C50
// iblis: differs the target type info is passed by value, which the ABI passes as a pointer to a copy

typedef void* (*Op_14063A750)(int nOp, Any_14063A750* pAny, void* pArg);

struct Any_14063A750
{
    Op_14063A750 pfnOp;                         // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_140548C50* pNode;                      // 0x20
};

struct TypeQuery_14063A750
{
    int nKind;                                  // 0x00
    int nTypeId;                                // 0x04
    struct { void* p0; void* p8; } tData;       // 0x08
};


// 0x000000014063A750
void* sub_000000014063A750(Any_14063A750* pThis)
{
    if (!pThis->pNode)
        return 0;
    Object_140629840* pType = sub_0000000140629840();
    TypeInfo_140629840 tType = pType->typeInfo;
    if (pThis->pNode->nId == tType.nId)
    {
        void* pResult = 0;
        TypeQuery_14063A750 tInfo;
        tInfo.nKind = 0;
        tInfo.nTypeId = 0;
        tInfo.tData = {};
        pThis->pfnOp(8, pThis, &tInfo);
        if (tInfo.nTypeId == GetTypeInfo_140629840().nId)
        {
            Op_14063A750 pfnOp = pThis->pfnOp;
            pResult = pfnOp(5, pThis, 0);
        }
        return pResult;
    }
    Link_140548C50* pLink = sub_0000000140548C50(pType->typeInfo, pThis->pNode);
    if (!pLink)
        return 0;
    CastFn_14063A750 pfnCast = pLink->pfnCast;
    Op_14063A750 pfnOp = pThis->pfnOp;
    return pfnCast(pfnOp(5, pThis, 0));
}
