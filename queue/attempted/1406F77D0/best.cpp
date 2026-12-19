#include <string.h>
// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_1406E7200
{
    const char* szData;
    unsigned long long nLength;

    StringView_1406E7200() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1406E7200
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406E7200 tName;     // 0x08

    TypeInfo_1406E7200(unsigned int nIndexIn, unsigned int nIdIn, StringView_1406E7200 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_000000014059BA80();   // 0x000000014059BA80

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_1406E7200 GetTypeInfo_1406E7200()
{
    const unsigned int nIndex = sub_000000014059BA80();
    const unsigned int nId = sub_000000014059BA80();
    return TypeInfo_1406E7200(nIndex, nId, StringView_1406E7200());
}
int sub_0000000140087430();   // 0x0000000140087430

struct Object_1406E7200;
Object_1406E7200* sub_00000001406E7200();

typedef int (*Callback_1406E7200)();
typedef Object_1406E7200* (*Accessor_1406E7200)();

struct Object_1406E7200
{
    TypeInfo_1406E7200 typeInfo;            // 0x00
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
    Callback_1406E7200 pfn50;               // 0x50
    Accessor_1406E7200 pfn58;               // 0x58
    Accessor_1406E7200 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_1406E7200()
        : typeInfo(GetTypeInfo_1406E7200())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0x290;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0x0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140087430;
        pfn58 = sub_00000001406E7200;
        pfn60 = sub_00000001406E7200;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

Object_1406E7200* sub_00000001406E7200();

struct Info_1405EDE80;
struct Any_1406F77D0;

typedef void* (*CastFn_1406F77D0)(void* pData);

struct Link_1405EDE80
{
    void* pUnk00;                               // 0x00
    Link_1405EDE80* pNext;                      // 0x08
    Info_1405EDE80* (*pfnGetInfo)();            // 0x10
    CastFn_1406F77D0 pfnCast;                   // 0x18
};

struct Info_1405EDE80
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_1405EDE80* pChildren;                  // 0x68
};

struct TypeKey_1406F77D0
{
    unsigned long long aWords[3];

    TypeKey_1406F77D0(const TypeKey_1406F77D0& rOther) { memcpy(this, &rOther, sizeof(*this)); }
};

Link_1405EDE80* sub_00000001405EDE80(TypeKey_1406F77D0 tTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80
// iblis: differs the target type info is passed by value, which the ABI passes as a pointer to a copy

typedef void* (*Op_1406F77D0)(int nOp, Any_1406F77D0* pAny, void* pArg);

struct Any_1406F77D0
{
    Op_1406F77D0 pfnOp;                         // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_1405EDE80* pNode;                      // 0x20
};

struct TypeQuery_1406F77D0
{
    int nKind;                                  // 0x00
    int nTypeId;                                // 0x04
    struct { void* p0; void* p8; } tData;       // 0x08
};


// 0x00000001406F77D0
void* sub_00000001406F77D0(Any_1406F77D0* pThis)
{
    if (!pThis->pNode)
        return 0;
    Object_1406E7200* pType = sub_00000001406E7200();
    TypeInfo_1406E7200 tType = pType->typeInfo;
    if (pThis->pNode->nId == tType.nId)
    {
        void* pResult = 0;
        TypeQuery_1406F77D0 tInfo;
        tInfo.nKind = 0;
        tInfo.nTypeId = 0;
        tInfo.tData = {};
        pThis->pfnOp(8, pThis, &tInfo);
        if (tInfo.nTypeId == GetTypeInfo_1406E7200().nId)
        {
            Op_1406F77D0 pfnOp = pThis->pfnOp;
            pResult = pfnOp(4, pThis, 0);
        }
        return pResult;
    }
    Link_1405EDE80* pLink = sub_00000001405EDE80(*(const TypeKey_1406F77D0*)&pType->typeInfo, pThis->pNode);
    if (!pLink)
        return 0;
    CastFn_1406F77D0 pfnCast = pLink->pfnCast;
    Op_1406F77D0 pfnOp = pThis->pfnOp;
    return pfnCast(pfnOp(4, pThis, 0));
}
