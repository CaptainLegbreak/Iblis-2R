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
struct MetaHandle_1406ED9E0
{
    MetaAny_140548580 tAny;
};

struct Any_1406F7330;
const void* sub_00000001406F7330(const Any_1406F7330* pAny);   // 0x00000001406F7330
struct MetaAny_1406F6E60;
bool sub_00000001406F6E60(MetaAny_1406F6E60* pAny);   // 0x00000001406F6E60
struct Any_1406F6A00;
const void* sub_00000001406F6A00(const Any_1406F6A00* pAny);   // 0x00000001406F6A00

// A 16-byte value copied whole.
struct Value16
{
    float aValues[4];
};

// The class as this setter sees it: the member at 0x24.
struct Class_1406ED9E0
{
    char aUnknown00[0x24];
    Value16 tMember;
};

// 0x00000001406ED9E0
bool sub_00000001406ED9E0(MetaHandle_1406ED9E0 tInstance, MetaAny_140548580 tValue)
{
    Class_1406ED9E0* pClass = (Class_1406ED9E0*)sub_00000001406F7330(reinterpret_cast<const Any_1406F7330*>(&tInstance.tAny));
    if (pClass && sub_00000001406F6E60(reinterpret_cast<MetaAny_1406F6E60*>(&tValue)))
    {
        pClass->tMember = *static_cast<const Value16*>(sub_00000001406F6A00(reinterpret_cast<const Any_1406F6A00*>(&tValue)));
        return true;
    }
    return false;
}
