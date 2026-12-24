// EnTT meta: meta_any::try_cast for one type (the type behind 0x140817F50). Written by contrib/families/anycast.py.
struct StringView_14084A180
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14084A180
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14084A180 tName;     // 0x08
    TypeInfo_14084A180() : nIndex(0), nId(0), tName() {}
    TypeInfo_14084A180(unsigned int nIndexIn, unsigned int nIdIn, StringView_14084A180 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14084A180& other) const { return nId == other.nId; }
};
int sub_0000000140844240();   // 0x0000000140844240

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14084A180 GetTypeInfo_14084A180()
{
    const unsigned int nIndex = sub_0000000140844240();
    const unsigned int nId = sub_0000000140844240();
    return TypeInfo_14084A180(nIndex, nId, StringView_14084A180{});
}

struct Descriptor_140817F50;
Descriptor_140817F50* sub_0000000140817F50();   // 0x0000000140817F50

// The meta type node as this function reads it: its type info first.
struct TypeNode_14084A180
{
    TypeInfo_14084A180 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_14084A180
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14084A180
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_14084A180;
typedef const void* (*AnyVtable_14084A180)(int nOp, const Any_14084A180* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14084A180
{
    AnyVtable_14084A180 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14084A180* pNode;      // 0x20

    TypeInfo_14084A180 Type() const
    {
        TypeInfo_14084A180 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14084A180 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14084A180
{
    TypeInfo_14084A180 tInfo;
};
inline BaseNode_14084A180* FindBase_14084A180(const IsBase_14084A180& tPredicate, TypeNode_14084A180* pNode)
{
    return reinterpret_cast<BaseNode_14084A180*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_14084A180*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x000000014084A180
const void* sub_000000014084A180(const Any_14084A180* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14084A180 tInfo = ((TypeNode_14084A180*)sub_0000000140817F50())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14084A180 tStored = pAny->Type();
            return tStored == GetTypeInfo_14084A180() ? pAny->Data() : nullptr;
        }
        BaseNode_14084A180* pBase = FindBase_14084A180(IsBase_14084A180{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
