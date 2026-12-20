// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance, allow_cast the value,
// store the value's cast into the member. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_140548580
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140548580
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140548580 tName;     // 0x08
};

struct MetaAny_140548580;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140548580
{
    TypeInfo_140548580 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140548580
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_140548580)(int nOp, const MetaAny_140548580* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140548580
{
    AnyVtable_140548580 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140548580* pNode;      // 0x20

    __forceinline ~MetaAny_140548580()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1408EC510
{
    MetaAny_140548580 tAny;
};

struct Any_1408F5210;
const void* sub_00000001408F5210(const Any_1408F5210* pAny);   // 0x00000001408F5210
struct MetaAny_1405A44B0;
bool sub_00000001405A44B0(MetaAny_1405A44B0* pAny);   // 0x00000001405A44B0
struct Any_1405BCEB0;
const void* sub_00000001405BCEB0(const Any_1405BCEB0* pAny);   // 0x00000001405BCEB0

// A 12-byte value copied whole.
struct Value12
{
    float x, y, z;
};

// The class as this setter sees it: the member at 0x185c.
struct Class_1408EC510
{
    char aUnknown00[0x185c];
    Value12 tMember;
};

// 0x00000001408EC510
bool sub_00000001408EC510(MetaHandle_1408EC510 tInstance, MetaAny_140548580 tValue)
{
    Class_1408EC510* pClass = (Class_1408EC510*)sub_00000001408F5210(reinterpret_cast<const Any_1408F5210*>(&tInstance.tAny));
    if (pClass && sub_00000001405A44B0(reinterpret_cast<MetaAny_1405A44B0*>(&tValue)))
    {
        const Value12 tCast = *static_cast<const Value12*>(sub_00000001405BCEB0(reinterpret_cast<const Any_1405BCEB0*>(&tValue)));
        pClass->tMember = tCast;
        return true;
    }
    return false;
}
