// 0x000000014081DA30  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
// iblis: std:c++17
struct Registry_14081DA30;
struct Component_14081DA30;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_14081DA30;
struct TypeDesc_140819140
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_14081DA30
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_14081DA30)(int nOp, const MetaAny_14081DA30* pAny, void* pOther);
struct Storage_1408584E0;
void* sub_00000001408584E0(int nOp, Storage_1408584E0* pStorage, void* pOther);   // 0x00000001408584E0
const TypeDesc_140819140* sub_0000000140819140();   // 0x0000000140819140

template <class T>
inline void Swap_14081DA30(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14081DA30
{
    AnyVtable_14081DA30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_14081DA30()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_14081DA30)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14081DA30(Component_14081DA30* pReference)
        : pfnVtable((AnyVtable_14081DA30)&sub_00000001408584E0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14081DA30 : BasicAny_14081DA30
{
    void (*pVtable)();              // 0x18
    const TypeDesc_140819140* pNode;      // 0x20

    __forceinline MetaAny_14081DA30() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14081DA30(Component_14081DA30* pReference)
        : BasicAny_14081DA30(pReference), pVtable(&sub_0000000140063C80), pNode(sub_0000000140819140())
    {
    }
    __forceinline MetaAny_14081DA30(MetaAny_14081DA30&& other) : MetaAny_14081DA30()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_14081DA30(pVtable, other.pVtable);
        Swap_14081DA30(pNode, other.pNode);
    }
    __forceinline MetaAny_14081DA30& operator=(MetaAny_14081DA30&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_14081DA30(other.pVtable, pVtable);
        Swap_14081DA30(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_14081DA30()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14081DA30
{
    MetaAny_14081DA30 tAny;

    __forceinline explicit MetaHandle_14081DA30(Component_14081DA30& tReference) { tAny = MetaAny_14081DA30(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14081DA30 { void* pReader; };
struct Value_14081DA30 { const void* pValue; };
void sub_0000000140675930(MetaHandle_14081DA30 tInstance, Reader_14081DA30 tReader, const Value_14081DA30& tValue);   // 0x0000000140675930

struct Pool_14081DB40
{
    Component_14081DA30& Emplace(Registry_14081DA30& tRegistry, unsigned int nEntity);   // 0x000000014081DB40
};
struct Registry_14081DA30
{
    Pool_14081DB40& Assure();   // 0x0000000140847A50
    Component_14081DA30& Emplace(unsigned int nEntity) { return Assure().Emplace(*this, nEntity); }
};

// 0x000000014081DA30
Component_14081DA30& sub_000000014081DA30(Registry_14081DA30& tRegistry, unsigned int nEntity, Reader_14081DA30 tReader, const Value_14081DA30& tValue)
{
    Component_14081DA30& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14081DA30(tComponent), tReader, Value_14081DA30(tValue));
    return tComponent;
}
