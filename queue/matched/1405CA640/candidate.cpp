// EnTT meta: meta_any::try_cast for one type (the type behind 0x1405BA530). Written by contrib/families/anycast.py.
struct StringView_1405CA640
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1405CA640
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405CA640 tName;     // 0x08
    TypeInfo_1405CA640() : nIndex(0), nId(0), tName() {}
    TypeInfo_1405CA640(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405CA640 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1405CA640& other) const { return nId == other.nId; }
};
int sub_00000001405C8A00();   // 0x00000001405C8A00

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1405CA640 GetTypeInfo_1405CA640()
{
    const unsigned int nIndex = sub_00000001405C8A00();
    const unsigned int nId = sub_00000001405C8A00();
    return TypeInfo_1405CA640(nIndex, nId, StringView_1405CA640{});
}

struct Object_1405BA530;
Object_1405BA530* sub_00000001405BA530();   // 0x00000001405BA530

// The meta type node as this function reads it: its type info first.
struct TypeNode_1405CA640
{
    TypeInfo_1405CA640 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_1405CA640
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1405CA640
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1405CA640;
typedef const void* (*AnyVtable_1405CA640)(int nOp, const Any_1405CA640* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1405CA640
{
    AnyVtable_1405CA640 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1405CA640* pNode;      // 0x20

    TypeInfo_1405CA640 Type() const
    {
        TypeInfo_1405CA640 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1405CA640 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1405CA640
{
    TypeInfo_1405CA640 tInfo;
};
inline BaseNode_1405CA640* FindBase_1405CA640(const IsBase_1405CA640& tPredicate, TypeNode_1405CA640* pNode)
{
    return reinterpret_cast<BaseNode_1405CA640*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_1405CA640*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x00000001405CA640
const void* sub_00000001405CA640(const Any_1405CA640* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1405CA640 tInfo = ((TypeNode_1405CA640*)sub_00000001405BA530())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1405CA640 tStored = pAny->Type();
            return tStored == GetTypeInfo_1405CA640() ? pAny->Data() : nullptr;
        }
        BaseNode_1405CA640* pBase = FindBase_1405CA640(IsBase_1405CA640{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
