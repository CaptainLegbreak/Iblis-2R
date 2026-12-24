// EnTT meta: meta_any::try_cast for one type (the type behind 0x14050A330).
struct StringView_14050A330
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14050A330
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14050A330 tName;     // 0x08
    TypeInfo_14050A330() : nIndex(0), nId(0), tName() {}
    TypeInfo_14050A330(unsigned int nIndexIn, unsigned int nIdIn, StringView_14050A330 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14050A330& other) const { return nId == other.nId; }
};
int sub_000000014052B5E0();   // 0x000000014052B5E0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14050A330 GetTypeInfo_14050A330()
{
    const unsigned int nIndex = sub_000000014052B5E0();
    const unsigned int nId = sub_000000014052B5E0();
    return TypeInfo_14050A330(nIndex, nId, StringView_14050A330{});
}

struct Object_14050A330;
Object_14050A330* sub_000000014050A330();   // 0x000000014050A330

// The meta type node as this function reads it: its type info first.
struct TypeNode_140536260
{
    TypeInfo_14050A330 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140536260
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140536260
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140536260;
typedef const void* (*AnyVtable_140536260)(int nOp, const Any_140536260* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140536260
{
    AnyVtable_140536260 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140536260* pNode;      // 0x20

    TypeInfo_14050A330 Type() const
    {
        TypeInfo_14050A330 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140536260 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140536260
{
    TypeInfo_14050A330 tInfo;
};
inline BaseNode_140536260* FindBase_140536260(const IsBase_140536260& tPredicate, TypeNode_140536260* pNode)
{
    return reinterpret_cast<BaseNode_140536260*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140536260*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140536260
const void* sub_0000000140536260(const Any_140536260* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14050A330 tInfo = reinterpret_cast<TypeNode_140536260*>(sub_000000014050A330())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14050A330 tStored = pAny->Type();
            return tStored == GetTypeInfo_14050A330() ? pAny->Data() : nullptr;
        }
        BaseNode_140536260* pBase = FindBase_140536260(IsBase_140536260{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
