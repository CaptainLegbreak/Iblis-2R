// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance, allow_cast the value,
// store the value's cast into the member. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_1404D9D30
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1404D9D30
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1404D9D30 tName;     // 0x08
};

struct MetaAny_1404D9D30;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1404D9D30
{
    TypeInfo_1404D9D30 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1404D9D30
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_1404D9D30)(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1404D9D30
{
    AnyVtable_1404D9D30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1404D9D30* pNode;      // 0x20

    __forceinline ~MetaAny_1404D9D30()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067B980
{
    MetaAny_1404D9D30 tAny;
};

struct Any_140687070;
const void* sub_0000000140687070(const Any_140687070* pAny);   // 0x0000000140687070
struct MetaAny_140687230;
bool sub_0000000140687230(MetaAny_140687230* pAny);   // 0x0000000140687230
struct Any_140686DD0;
const void* sub_0000000140686DD0(const Any_140686DD0* pAny);   // 0x0000000140686DD0

// A 16-byte value copied whole.
struct Value16
{
    float aValues[4];
};

// The class as this setter sees it: the member at 0x18.
struct Class_14067B980
{
    char aUnknown00[0x18];
    Value16 tMember;
};

// 0x000000014067B980
bool sub_000000014067B980(MetaHandle_14067B980 tInstance, MetaAny_1404D9D30 tValue)
{
    Class_14067B980* pClass = (Class_14067B980*)sub_0000000140687070(reinterpret_cast<const Any_140687070*>(&tInstance.tAny));
    if (pClass && sub_0000000140687230(reinterpret_cast<MetaAny_140687230*>(&tValue)))
    {
        pClass->tMember = *static_cast<const Value16*>(sub_0000000140686DD0(reinterpret_cast<const Any_140686DD0*>(&tValue)));
        return true;
    }
    return false;
}
