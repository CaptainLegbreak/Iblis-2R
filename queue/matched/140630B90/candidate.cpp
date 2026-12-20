// Ported by tools/clone_port.py from the verified 0x0000000140582430 (sub_0000000140582430): the same code once relocations are masked.
// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance, allow_cast the value,
// store the value's cast into the member. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_140639BF0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140639BF0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140639BF0 tName;     // 0x08
};

struct MetaAny_140639BF0;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140639BF0
{
    TypeInfo_140639BF0 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140639BF0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_140639BF0)(int nOp, const MetaAny_140639BF0* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140639BF0
{
    AnyVtable_140639BF0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140639BF0* pNode;      // 0x20

    __forceinline ~MetaAny_140639BF0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_140582430
{
    MetaAny_140639BF0 tAny;
};

struct Any_140639DD0;
const void* sub_0000000140639DD0(const Any_140639DD0* pAny);   // 0x0000000140639DD0
bool sub_0000000140639BF0(MetaAny_140639BF0* pAny);   // 0x0000000140639BF0
struct Any_14063C890;
const void* sub_000000014063C890(const Any_14063C890* pAny);   // 0x000000014063C890

// The class as this setter sees it: the member at 0x10.
struct Class_140582430
{
    char aUnknown00[0x10];
    int tMember;
};

// 0x0000000140630B90
bool sub_0000000140630B90(MetaHandle_140582430 tInstance, MetaAny_140639BF0 tValue)
{
    Class_140582430* pClass = (Class_140582430*)sub_0000000140639DD0(reinterpret_cast<const Any_140639DD0*>(&tInstance.tAny));
    if (pClass && sub_0000000140639BF0(&tValue))
    {
        pClass->tMember = *static_cast<const int*>(sub_000000014063C890(reinterpret_cast<const Any_14063C890*>(&tValue)));
        return true;
    }
    return false;
}
