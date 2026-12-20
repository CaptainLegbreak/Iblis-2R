// EnTT meta: meta_any::try_cast for one type (the type behind 0x14082CC40). Written by contrib/families/anycast.py.
struct StringView_140836430
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140836430
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140836430 tName;     // 0x08
    TypeInfo_140836430() : nIndex(0), nId(0), tName() {}
    TypeInfo_140836430(unsigned int nIndexIn, unsigned int nIdIn, StringView_140836430 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140836430& other) const { return nId == other.nId; }
};
int sub_0000000140706300();   // 0x0000000140706300

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140836430 GetTypeInfo_140836430()
{
    const unsigned int nIndex = sub_0000000140706300();
    const unsigned int nId = sub_0000000140706300();
    return TypeInfo_140836430(nIndex, nId, StringView_140836430{});
}

struct Descriptor_14082CC40;
Descriptor_14082CC40* sub_000000014082CC40();   // 0x000000014082CC40

// The meta type node as this function reads it: its type info first.
struct TypeNode_140836430
{
    TypeInfo_140836430 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_140836430
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140836430
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140836430;
typedef const void* (*AnyVtable_140836430)(int nOp, const Any_140836430* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140836430
{
    AnyVtable_140836430 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140836430* pNode;      // 0x20

    TypeInfo_140836430 Type() const
    {
        TypeInfo_140836430 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140836430 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140836430
{
    TypeInfo_140836430 tInfo;
};
inline BaseNode_140836430* FindBase_140836430(const IsBase_140836430& tPredicate, TypeNode_140836430* pNode)
{
    return reinterpret_cast<BaseNode_140836430*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_140836430*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x0000000140836430
const void* sub_0000000140836430(const Any_140836430* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140836430 tInfo = ((TypeNode_140836430*)sub_000000014082CC40())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140836430 tStored = pAny->Type();
            return tStored == GetTypeInfo_140836430() ? pAny->Data() : nullptr;
        }
        BaseNode_140836430* pBase = FindBase_140836430(IsBase_140836430{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
