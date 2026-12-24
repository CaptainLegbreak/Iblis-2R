// EnTT meta: meta_any::try_cast for one type (the type behind 0x1405BA420). Written by contrib/families/anycast.py.
struct StringView_1405CD0E0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1405CD0E0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405CD0E0 tName;     // 0x08
    TypeInfo_1405CD0E0() : nIndex(0), nId(0), tName() {}
    TypeInfo_1405CD0E0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405CD0E0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1405CD0E0& other) const { return nId == other.nId; }
};
int sub_00000001405C8A60();   // 0x00000001405C8A60

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1405CD0E0 GetTypeInfo_1405CD0E0()
{
    const unsigned int nIndex = sub_00000001405C8A60();
    const unsigned int nId = sub_00000001405C8A60();
    return TypeInfo_1405CD0E0(nIndex, nId, StringView_1405CD0E0{});
}

struct Object_1405BA420;
Object_1405BA420* sub_00000001405BA420();   // 0x00000001405BA420

// The meta type node as this function reads it: its type info first.
struct TypeNode_1405CD0E0
{
    TypeInfo_1405CD0E0 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_1405CD0E0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1405CD0E0
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1405CD0E0;
typedef const void* (*AnyVtable_1405CD0E0)(int nOp, const Any_1405CD0E0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1405CD0E0
{
    AnyVtable_1405CD0E0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1405CD0E0* pNode;      // 0x20

    TypeInfo_1405CD0E0 Type() const
    {
        TypeInfo_1405CD0E0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1405CD0E0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1405CD0E0
{
    TypeInfo_1405CD0E0 tInfo;
};
inline BaseNode_1405CD0E0* FindBase_1405CD0E0(const IsBase_1405CD0E0& tPredicate, TypeNode_1405CD0E0* pNode)
{
    return reinterpret_cast<BaseNode_1405CD0E0*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_1405CD0E0*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x00000001405CD0E0
const void* sub_00000001405CD0E0(const Any_1405CD0E0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1405CD0E0 tInfo = ((TypeNode_1405CD0E0*)sub_00000001405BA420())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1405CD0E0 tStored = pAny->Type();
            return tStored == GetTypeInfo_1405CD0E0() ? pAny->Data() : nullptr;
        }
        BaseNode_1405CD0E0* pBase = FindBase_1405CD0E0(IsBase_1405CD0E0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
