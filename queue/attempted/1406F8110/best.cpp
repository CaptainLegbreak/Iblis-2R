// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_1406E6CB0
{
    const char* szData;
    unsigned long long nLength;

    StringView_1406E6CB0() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_1406E6CB0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406E6CB0 tName;     // 0x08

    TypeInfo_1406E6CB0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1406E6CB0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_00000001401B21F0();   // 0x00000001401B21F0

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_1406E6CB0 GetTypeInfo_1406E6CB0()
{
    const unsigned int nIndex = sub_00000001401B21F0();
    const unsigned int nId = sub_00000001401B21F0();
    return TypeInfo_1406E6CB0(nIndex, nId, StringView_1406E6CB0());
}
int sub_0000000140087430();   // 0x0000000140087430

struct Object_1406E6CB0;
Object_1406E6CB0* sub_00000001406E6CB0();

typedef int (*Callback_1406E6CB0)();
typedef Object_1406E6CB0* (*Accessor_1406E6CB0)();

struct Object_1406E6CB0
{
    TypeInfo_1406E6CB0 typeInfo;            // 0x00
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
    Callback_1406E6CB0 pfn50;               // 0x50
    Accessor_1406E6CB0 pfn58;               // 0x58
    Accessor_1406E6CB0 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_1406E6CB0()
        : typeInfo(GetTypeInfo_1406E6CB0())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0x80;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0x0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140087430;
        pfn58 = sub_00000001406E6CB0;
        pfn60 = sub_00000001406E6CB0;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

struct Info_1405EDE80;

struct Link_1405EDE80
{
    void* pUnk00;                               // 0x00
    Link_1405EDE80* pNext;                      // 0x08
    Info_1405EDE80* (*pfnGetInfo)();            // 0x10
};

struct Info_1405EDE80
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_1405EDE80* pChildren;                  // 0x68
};

Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// The type-erased value (EnTT basic_any shape) whose operation function is its first member: operation 8 fills a type
// info, 4 returns the stored object's address.
struct StringView
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo
{
    unsigned int nIndex;
    unsigned int nId;
    StringView tName;
    TypeInfo() : nIndex(0), nId(0), tName()
    {
    }
};
struct Any
{
    void* (*pfnVtable)(int nOperation, const Any* pAny, void* pOther);
};

// A reflected value: the erased storage, then the node of its type.
struct MetaAny_1406F8110
{
    Any tStorage;                               // 0x00
    char aStorage08[0x20 - 0x08];               // 0x08
    Info_1405EDE80* pNode;                      // 0x20
};

// A base-class entry of a type node: its link and type accessor, then the cast to that base.
struct BaseLink_1406F8110
{
    Link_1405EDE80 tLink;                       // 0x00
    void* (*pfnCast)(void* pObject);            // 0x18
};

// Finds the base entry of pNode whose type is tInfo's, searching the bases' bases too.
inline BaseLink_1406F8110* FindBase_1406F8110(TypeInfo_1406E6CB0 tInfo, Info_1405EDE80* pNode)
{
    return (BaseLink_1406F8110*)sub_00000001405EDE80((Info_1405EDE80*)&tInfo, pNode);
}

// Returns the stored object as this type: directly when the value holds exactly this type, else through the cast of
// the matching base found in the node's bases; null when neither applies (EnTT meta_any::try_cast).
// 0x00000001406F8110
void* sub_00000001406F8110(MetaAny_1406F8110* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1406E6CB0 tInfo = sub_00000001406E6CB0()->typeInfo;
        if (pAny->pNode->nId == tInfo.nId)
        {
            TypeInfo tHeld;
            pAny->tStorage.pfnVtable(8, &pAny->tStorage, &tHeld);
            void* pObject = nullptr;
            if (tHeld.nId == GetTypeInfo_1406E6CB0().nId)
            {
                void* (*pfnVtable)(int, const Any*, void*) = pAny->tStorage.pfnVtable;
                pObject = pfnVtable(4, &pAny->tStorage, nullptr);
            }
            return pObject;
        }
        if (BaseLink_1406F8110* pBase = FindBase_1406F8110(tInfo, pAny->pNode))
        {
            void* (*pfnCast)(void*) = pBase->pfnCast;
            void* (*pfnVtable)(int, const Any*, void*) = pAny->tStorage.pfnVtable;
            return pfnCast(pfnVtable(4, &pAny->tStorage, nullptr));
        }
    }
    return nullptr;
}
