// EnTT meta: a data setter that goes through a function: try_cast the instance, allow_cast the value,
// pass the value's cast to the function. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_140687AA0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140687AA0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140687AA0 tName;     // 0x08
};

struct MetaAny_140687AA0;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140687AA0
{
    TypeInfo_140687AA0 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140687AA0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_140687AA0)(int nOp, const MetaAny_140687AA0* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140687AA0
{
    AnyVtable_140687AA0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140687AA0* pNode;      // 0x20

    __forceinline ~MetaAny_140687AA0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F440
{
    MetaAny_140687AA0 tAny;
};

struct Any_1406879C0;
const void* sub_00000001406879C0(const Any_1406879C0* pAny);   // 0x00000001406879C0
bool sub_0000000140687AA0(MetaAny_140687AA0* pAny);   // 0x0000000140687AA0
struct Any_14068A530;
const void* sub_000000014068A530(const Any_14068A530* pAny);   // 0x000000014068A530

// The class, opaque here, and the function that sets it from the text.
struct Code_140698A70;
void sub_0000000140698A70(Code_140698A70* pCode, const char* szText);   // 0x0000000140698A70

// 0x000000014067F440
bool sub_000000014067F440(MetaHandle_14067F440 tInstance, MetaAny_140687AA0 tValue)
{
    Code_140698A70* pClass = (Code_140698A70*)(sub_00000001406879C0(reinterpret_cast<const Any_1406879C0*>(&tInstance.tAny)));
    if (pClass && sub_0000000140687AA0(&tValue))
    {
        sub_0000000140698A70(pClass, *static_cast<const char* const*>(sub_000000014068A530(reinterpret_cast<const Any_14068A530*>(&tValue))));
        return true;
    }
    return false;
}
