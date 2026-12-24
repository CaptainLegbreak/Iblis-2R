// iblis: std:c++17
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// EnTT meta: meta_getter<Type, &Type::member> for one data member: a meta_any holding a copy of the member, or an
// empty one when the instance is not a Type. The handle is taken by value and destroyed here.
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
};

typedef void* (*AnyVtable_1404D9D30)(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);

int sub_0000000140078600();   // 0x0000000140078600
void* sub_000000014068E4A0(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);   // 0x000000014068E4A0
void sub_0000000140063C80();   // 0x0000000140063C80
struct Object_140677F60;
Object_140677F60* sub_0000000140677F60();   // 0x0000000140677F60
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

template <class T>
inline void Swap_1404D9D30(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

struct BasicAny_140684E60
{
    AnyVtable_1404D9D30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    struct MoveTag {};
    __forceinline explicit BasicAny_140684E60(MoveTag)
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        _ReadWriteBarrier();
        pStorage08 = nullptr;
    }
    __forceinline BasicAny_140684E60()
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140684E60(void* const& tValue)
        : pStorage08(nullptr)
    {
        _ReadWriteBarrier();
        pfnVtable = (AnyVtable_1404D9D30)&sub_000000014068E4A0;
        _ReadWriteBarrier();
        pStorage08 = tValue;
        _ReadWriteBarrier();
    }
};

struct MetaAny_1404D9D30 : BasicAny_140684E60
{
    void (*pVtable)();              // 0x18
    TypeNode_1404D9D30* pNode;      // 0x20

    __forceinline MetaAny_1404D9D30()
        : BasicAny_140684E60(), pVtable(nullptr), pNode(nullptr)
    {
    }
    __forceinline explicit MetaAny_1404D9D30(void* const& tValue)
        : BasicAny_140684E60(tValue), pVtable(&sub_0000000140063C80),
          pNode((TypeNode_1404D9D30*)sub_0000000140677F60())
    {
    }
    __forceinline MetaAny_1404D9D30(MetaAny_1404D9D30&& other)
        : BasicAny_140684E60(BasicAny_140684E60::MoveTag()), pVtable(nullptr), pNode(nullptr)
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_1404D9D30(pVtable, other.pVtable);
        Swap_1404D9D30(pNode, other.pNode);
    }
    __forceinline ~MetaAny_1404D9D30()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

struct MetaHandle_140684E60
{
    MetaAny_1404D9D30 tAny;
};

struct Any_140688DC0;
const void* sub_0000000140688DC0(const Any_140688DC0* pAny);   // 0x0000000140688DC0

#pragma pack(push, 1)
struct Class_140684E60
{
    char aUnknown00[0x4];
    void* tMember;
};
#pragma pack(pop)

// 0x0000000140684E60
MetaAny_1404D9D30 sub_0000000140684E60(MetaHandle_140684E60 tInstance)
{
    const Class_140684E60* pClass = (const Class_140684E60*)sub_0000000140688DC0(reinterpret_cast<const Any_140688DC0*>(&tInstance.tAny));
    return pClass ? MetaAny_1404D9D30(pClass->tMember) : MetaAny_1404D9D30();
}
