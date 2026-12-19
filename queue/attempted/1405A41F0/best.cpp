// Returns a function-local static type descriptor, built on first use: its type info and then its fields, two of
// which point back at this accessor. Written by contrib/families/typedesc.py.
struct StringView_140579A00
{
    const char* szData;
    unsigned long long nLength;

    StringView_140579A00() : szData(nullptr), nLength(0) {}
};

struct TypeInfo_140579A00
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140579A00 tName;     // 0x08

    TypeInfo_140579A00(unsigned int nIndexIn, unsigned int nIdIn, StringView_140579A00 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

int sub_000000014059B430();   // 0x000000014059B430

// The type's info: its index and id (both from the shared counter, taken once) and an empty name.
__forceinline TypeInfo_140579A00 GetTypeInfo_140579A00()
{
    const unsigned int nIndex = sub_000000014059B430();
    const unsigned int nId = sub_000000014059B430();
    return TypeInfo_140579A00(nIndex, nId, StringView_140579A00());
}
int sub_0000000140087430();   // 0x0000000140087430

struct Object_140579A00;
Object_140579A00* sub_0000000140579A00();

typedef int (*Callback_140579A00)();
typedef Object_140579A00* (*Accessor_140579A00)();

struct Object_140579A00
{
    TypeInfo_140579A00 typeInfo;            // 0x00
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
    Callback_140579A00 pfn50;               // 0x50
    Accessor_140579A00 pfn58;               // 0x58
    Accessor_140579A00 pfn60;               // 0x60
    unsigned long long n68;                 // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    unsigned long long n90;                 // 0x90

    __forceinline Object_140579A00()
        : typeInfo(GetTypeInfo_140579A00())
    {
        n18 = 0;
        p20 = nullptr;
        p28 = nullptr;
        n30 = 0x70;
        n38 = 0;
        n3C = 0x10000;
        n40 = 0x0;
        n44 = 0;
        n48 = 0;
        pfn50 = sub_0000000140087430;
        pfn58 = sub_0000000140579A00;
        pfn60 = sub_0000000140579A00;
        n68 = 0;
        p70 = nullptr;
        p78 = nullptr;
        p80 = nullptr;
        p88 = nullptr;
        n90 = 0;
    }
};

struct Info_140548C50;

struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
};

struct Info_140548C50
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_140548C50* pChildren;                  // 0x68
};

Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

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
struct MetaAny_1405A41F0
{
    Any tStorage;                               // 0x00
    char aStorage08[0x20 - 0x08];               // 0x08
    Info_140548C50* pNode;                      // 0x20
};

// A base-class entry of a type node: its link and type accessor, then the cast to that base.
struct BaseLink_1405A41F0
{
    Link_140548C50 tLink;                       // 0x00
    void* (*pfnCast)(void* pObject);            // 0x18
};

// Finds the base entry of pNode whose type is tInfo's, searching the bases' bases too.
inline BaseLink_1405A41F0* FindBase_1405A41F0(TypeInfo_140579A00 tInfo, Info_140548C50* pNode)
{
    return (BaseLink_1405A41F0*)sub_0000000140548C50((Info_140548C50*)&tInfo, pNode);
}

// The cast once the wanted type's node is known: exact type first, then a base.
inline void* TryCast_1405A41F0(MetaAny_1405A41F0* pAny, const Object_140579A00* pType)
{
    const TypeInfo_140579A00 tInfo = pType->typeInfo;
    if (pAny->pNode->nId == tInfo.nId)
    {
        TypeInfo tHeld;
        pAny->tStorage.pfnVtable(8, &pAny->tStorage, &tHeld);
        void* pObject = nullptr;
        if (tHeld.nId == GetTypeInfo_140579A00().nId)
        {
            void* (*pfnVtable)(int, const Any*, void*) = pAny->tStorage.pfnVtable;
            pObject = pfnVtable(4, &pAny->tStorage, nullptr);
        }
        return pObject;
    }
    if (BaseLink_1405A41F0* pBase = FindBase_1405A41F0(tInfo, pAny->pNode))
    {
        void* (*pfnCast)(void*) = pBase->pfnCast;
        void* (*pfnVtable)(int, const Any*, void*) = pAny->tStorage.pfnVtable;
        return pfnCast(pfnVtable(4, &pAny->tStorage, nullptr));
    }
    return nullptr;
}

// Returns the stored object as this type: directly when the value holds exactly this type, else through the cast of
// the matching base found in the node's bases; null when neither applies (EnTT meta_any::try_cast).
// 0x00000001405A41F0
void* sub_00000001405A41F0(MetaAny_1405A41F0* pAny)
{
    if (!pAny->pNode)
        return nullptr;
    return TryCast_1405A41F0(pAny, sub_0000000140579A00());
}
