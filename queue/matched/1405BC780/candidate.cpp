// EnTT meta: meta_any::try_cast for one type (the type behind 0x140579D30). Written by contrib/families/anycast.py.
struct StringView_1405BC780
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1405BC780
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405BC780 tName;     // 0x08
    TypeInfo_1405BC780() : nIndex(0), nId(0), tName() {}
    TypeInfo_1405BC780(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405BC780 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1405BC780& other) const { return nId == other.nId; }
};
int sub_0000000140599CD0();   // 0x0000000140599CD0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1405BC780 GetTypeInfo_1405BC780()
{
    const unsigned int nIndex = sub_0000000140599CD0();
    const unsigned int nId = sub_0000000140599CD0();
    return TypeInfo_1405BC780(nIndex, nId, StringView_1405BC780{});
}

struct Object_140579D30;
Object_140579D30* sub_0000000140579D30();   // 0x0000000140579D30

// The meta type node as this function reads it: its type info first.
struct TypeNode_1405BC780
{
    TypeInfo_1405BC780 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_1405BC780
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1405BC780
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1405BC780;
typedef const void* (*AnyVtable_1405BC780)(int nOp, const Any_1405BC780* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1405BC780
{
    AnyVtable_1405BC780 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1405BC780* pNode;      // 0x20

    TypeInfo_1405BC780 Type() const
    {
        TypeInfo_1405BC780 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1405BC780 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1405BC780
{
    TypeInfo_1405BC780 tInfo;
};
inline BaseNode_1405BC780* FindBase_1405BC780(const IsBase_1405BC780& tPredicate, TypeNode_1405BC780* pNode)
{
    return reinterpret_cast<BaseNode_1405BC780*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_1405BC780*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x00000001405BC780
const void* sub_00000001405BC780(const Any_1405BC780* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1405BC780 tInfo = ((TypeNode_1405BC780*)sub_0000000140579D30())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1405BC780 tStored = pAny->Type();
            return tStored == GetTypeInfo_1405BC780() ? pAny->Data() : nullptr;
        }
        BaseNode_1405BC780* pBase = FindBase_1405BC780(IsBase_1405BC780{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
