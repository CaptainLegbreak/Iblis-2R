// EnTT meta: meta_any::try_cast for one type (the type behind 0x1405B9830). Written by contrib/families/anycast.py.
struct StringView_1405CD460
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1405CD460
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405CD460 tName;     // 0x08
    TypeInfo_1405CD460() : nIndex(0), nId(0), tName() {}
    TypeInfo_1405CD460(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405CD460 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1405CD460& other) const { return nId == other.nId; }
};
int sub_00000001405C8CA0();   // 0x00000001405C8CA0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1405CD460 GetTypeInfo_1405CD460()
{
    const unsigned int nIndex = sub_00000001405C8CA0();
    const unsigned int nId = sub_00000001405C8CA0();
    return TypeInfo_1405CD460(nIndex, nId, StringView_1405CD460{});
}

struct Object_1405B9830;
Object_1405B9830* sub_00000001405B9830();   // 0x00000001405B9830

// The meta type node as this function reads it: its type info first.
struct TypeNode_1405CD460
{
    TypeInfo_1405CD460 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_1405CD460
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1405CD460
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1405CD460;
typedef const void* (*AnyVtable_1405CD460)(int nOp, const Any_1405CD460* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1405CD460
{
    AnyVtable_1405CD460 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1405CD460* pNode;      // 0x20

    TypeInfo_1405CD460 Type() const
    {
        TypeInfo_1405CD460 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1405CD460 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1405CD460
{
    TypeInfo_1405CD460 tInfo;
};
inline BaseNode_1405CD460* FindBase_1405CD460(const IsBase_1405CD460& tPredicate, TypeNode_1405CD460* pNode)
{
    return reinterpret_cast<BaseNode_1405CD460*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_1405CD460*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x00000001405CD460
const void* sub_00000001405CD460(const Any_1405CD460* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1405CD460 tInfo = ((TypeNode_1405CD460*)sub_00000001405B9830())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1405CD460 tStored = pAny->Type();
            return tStored == GetTypeInfo_1405CD460() ? pAny->Data() : nullptr;
        }
        BaseNode_1405CD460* pBase = FindBase_1405CD460(IsBase_1405CD460{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
