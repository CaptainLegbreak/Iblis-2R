// EnTT meta: meta_any::try_cast for one type (the type behind 0x140818C00). Written by contrib/families/anycast.py.
struct StringView_140848370
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140848370
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140848370 tName;     // 0x08
    TypeInfo_140848370() : nIndex(0), nId(0), tName() {}
    TypeInfo_140848370(unsigned int nIndexIn, unsigned int nIdIn, StringView_140848370 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140848370& other) const { return nId == other.nId; }
};
int sub_0000000140844000();   // 0x0000000140844000

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140848370 GetTypeInfo_140848370()
{
    const unsigned int nIndex = sub_0000000140844000();
    const unsigned int nId = sub_0000000140844000();
    return TypeInfo_140848370(nIndex, nId, StringView_140848370{});
}

struct Descriptor_140818C00;
Descriptor_140818C00* sub_0000000140818C00();   // 0x0000000140818C00

// The meta type node as this function reads it: its type info first.
struct TypeNode_140848370
{
    TypeInfo_140848370 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140848370
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140848370
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140848370;
typedef const void* (*AnyVtable_140848370)(int nOp, const Any_140848370* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140848370
{
    AnyVtable_140848370 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140848370* pNode;      // 0x20

    TypeInfo_140848370 Type() const
    {
        TypeInfo_140848370 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140848370 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140848370
{
    TypeInfo_140848370 tInfo;
};
inline BaseNode_140848370* FindBase_140848370(const IsBase_140848370& tPredicate, TypeNode_140848370* pNode)
{
    return reinterpret_cast<BaseNode_140848370*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140848370*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140848370
const void* sub_0000000140848370(const Any_140848370* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140848370 tInfo = ((TypeNode_140848370*)sub_0000000140818C00())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140848370 tStored = pAny->Type();
            return tStored == GetTypeInfo_140848370() ? pAny->Data() : nullptr;
        }
        BaseNode_140848370* pBase = FindBase_140848370(IsBase_140848370{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
