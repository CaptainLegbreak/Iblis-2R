// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_140578B20
{
    const char* szData;
    unsigned long long nLength;

    StringView_140578B20() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_140578B20
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140578B20 tName;     // 0x08

    TypeInfo_140578B20(unsigned int nIndexIn, unsigned int nIdIn, StringView_140578B20 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_000000014059B8F0();   // 0x000000014059B8F0

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_140578B20 GetTypeInfo_140578B20()
{
    const unsigned int nIndex = sub_000000014059B8F0();
    const unsigned int nId = sub_000000014059B8F0();
    return TypeInfo_140578B20(nIndex, nId, StringView_140578B20());
}
int sub_0000000140087430();   // 0x0000000140087430

struct Object_140578B20;
Object_140578B20* sub_0000000140578B20();

typedef int (*Callback_140578B20)();
typedef Object_140578B20* (*Accessor_140578B20)();

struct Object_140578B20
{
    TypeInfo_140578B20 typeInfo;            // 0x00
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
    Callback_140578B20 pfn50;               // 0x50
    Accessor_140578B20 pfn58;               // 0x58
    Accessor_140578B20 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_140578B20()
        : typeInfo(GetTypeInfo_140578B20())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0x10;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0x0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140087430;
        pfn58 = sub_0000000140578B20;
        pfn60 = sub_0000000140578B20;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

Object_140578B20* sub_0000000140578B20();

struct Info_140548C50;
struct Any_1405A4F60;

typedef void* (*CastFn_1405A4F60)(void* pData);

struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
    CastFn_1405A4F60 pfnCast;                   // 0x18
};

struct Info_140548C50
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_140548C50* pChildren;                  // 0x68
};

Link_140548C50* sub_0000000140548C50(TypeInfo_140578B20 tTarget, Info_140548C50* pInfo);   // 0x0000000140548C50
// iblis: differs the target type info is passed by value, which the ABI passes as a pointer to a copy

typedef void* (*Op_1405A4F60)(int nOp, Any_1405A4F60* pAny, void* pArg);

struct Any_1405A4F60
{
    Op_1405A4F60 pfnOp;                         // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_140548C50* pNode;                      // 0x20
};

struct TypeQuery_1405A4F60
{
    int nKind;                                  // 0x00
    int nTypeId;                                // 0x04
    struct { void* p0; void* p8; } tData;       // 0x08
};


// 0x00000001405A4F60
void* sub_00000001405A4F60(Any_1405A4F60* pThis)
{
    if (!pThis->pNode)
        return 0;
    Object_140578B20* pType = sub_0000000140578B20();
    TypeInfo_140578B20 tType = pType->typeInfo;
    if (pThis->pNode->nId == tType.nId)
    {
        void* pResult = 0;
        TypeQuery_1405A4F60 tInfo;
        tInfo.nKind = 0;
        tInfo.nTypeId = 0;
        tInfo.tData = {};
        pThis->pfnOp(8, pThis, &tInfo);
        if (tInfo.nTypeId == GetTypeInfo_140578B20().nId)
        {
            Op_1405A4F60 pfnOp = pThis->pfnOp;
            pResult = pfnOp(5, pThis, 0);
        }
        return pResult;
    }
    Link_140548C50* pLink = sub_0000000140548C50(pType->typeInfo, pThis->pNode);
    if (!pLink)
        return 0;
    CastFn_1405A4F60 pfnCast = pLink->pfnCast;
    Op_1405A4F60 pfnOp = pThis->pfnOp;
    return pfnCast(pfnOp(5, pThis, 0));
}
