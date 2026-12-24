// EnTT meta: meta_any::try_cast for one type (the type behind 0x140819250). Written by contrib/families/anycast.py.
struct StringView_140851010
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140851010
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140851010 tName;     // 0x08
    TypeInfo_140851010() : nIndex(0), nId(0), tName() {}
    TypeInfo_140851010(unsigned int nIndexIn, unsigned int nIdIn, StringView_140851010 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140851010& other) const { return nId == other.nId; }
};
int sub_0000000140843EE0();   // 0x0000000140843EE0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140851010 GetTypeInfo_140851010()
{
    const unsigned int nIndex = sub_0000000140843EE0();
    const unsigned int nId = sub_0000000140843EE0();
    return TypeInfo_140851010(nIndex, nId, StringView_140851010{});
}

struct Object_140819250;
Object_140819250* sub_0000000140819250();   // 0x0000000140819250

// The meta type node as this function reads it: its type info first.
struct TypeNode_140851010
{
    TypeInfo_140851010 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140851010
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140851010
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140851010;
typedef const void* (*AnyVtable_140851010)(int nOp, const Any_140851010* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140851010
{
    AnyVtable_140851010 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140851010* pNode;      // 0x20

    TypeInfo_140851010 Type() const
    {
        TypeInfo_140851010 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140851010 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140851010
{
    TypeInfo_140851010 tInfo;
};
inline BaseNode_140851010* FindBase_140851010(const IsBase_140851010& tPredicate, TypeNode_140851010* pNode)
{
    return reinterpret_cast<BaseNode_140851010*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140851010*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140851010
const void* sub_0000000140851010(const Any_140851010* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140851010 tInfo = ((TypeNode_140851010*)sub_0000000140819250())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140851010 tStored = pAny->Type();
            return tStored == GetTypeInfo_140851010() ? pAny->Data() : nullptr;
        }
        BaseNode_140851010* pBase = FindBase_140851010(IsBase_140851010{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
