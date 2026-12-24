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
struct MetaHandle_140829BD0
{
    MetaAny_1404D9D30 tAny;
};

struct Any_140849360;
const void* sub_0000000140849360(const Any_140849360* pAny);   // 0x0000000140849360
struct MetaAny_140849440;
bool sub_0000000140849440(MetaAny_140849440* pAny);   // 0x0000000140849440
struct Any_140686F90;
const void* sub_0000000140686F90(const Any_140686F90* pAny);   // 0x0000000140686F90

// A 16-byte value copied whole.
struct Value16
{
    float aValues[4];
};

// The class as this setter sees it: the member at 0x20.
struct Class_140829BD0
{
    char aUnknown00[0x20];
    Value16 tMember;
};

// 0x0000000140829BD0
bool sub_0000000140829BD0(MetaHandle_140829BD0 tInstance, MetaAny_1404D9D30 tValue)
{
    Class_140829BD0* pClass = (Class_140829BD0*)sub_0000000140849360(reinterpret_cast<const Any_140849360*>(&tInstance.tAny));
    if (pClass && sub_0000000140849440(reinterpret_cast<MetaAny_140849440*>(&tValue)))
    {
        pClass->tMember = *static_cast<const Value16*>(sub_0000000140686F90(reinterpret_cast<const Any_140686F90*>(&tValue)));
        return true;
    }
    return false;
}
