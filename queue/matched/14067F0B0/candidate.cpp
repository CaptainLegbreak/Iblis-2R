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
struct MetaHandle_14067F0B0
{
    MetaAny_1404D9D30 tAny;
};

struct Any_1406879C0;
const void* sub_00000001406879C0(const Any_1406879C0* pAny);   // 0x00000001406879C0
struct MetaAny_140687AA0;
bool sub_0000000140687AA0(MetaAny_140687AA0* pAny);   // 0x0000000140687AA0
struct Any_14068A530;
const void* sub_000000014068A530(const Any_14068A530* pAny);   // 0x000000014068A530

// The class as this setter sees it: the member at 0x0.
struct Class_14067F0B0
{
    long long tMember;
};

// Stores the value through the member's own assignment.
void sub_00000001406989F0(Class_14067F0B0* pClass, long long tValue);   // 0x00000001406989F0
// 0x000000014067F0B0
bool sub_000000014067F0B0(MetaHandle_14067F0B0 tInstance, MetaAny_1404D9D30 tValue)
{
    Class_14067F0B0* pClass = (Class_14067F0B0*)sub_00000001406879C0(reinterpret_cast<const Any_1406879C0*>(&tInstance.tAny));
    if (pClass && sub_0000000140687AA0(reinterpret_cast<MetaAny_140687AA0*>(&tValue)))
    {
        sub_00000001406989F0(pClass, *static_cast<const long long*>(sub_000000014068A530(reinterpret_cast<const Any_14068A530*>(&tValue))));
        return true;
    }
    return false;
}
