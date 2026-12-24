// 0x000000014082DF20  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
// iblis: std:c++17
struct Registry_14082E020;
struct Component_14082E020;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_14067F590;
struct Descriptor_1406776E0
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_14067F590
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_14067F590)(int nOp, const MetaAny_14067F590* pAny, void* pOther);
struct Storage_14085A210;
void* sub_000000014085A210(int nOp, Storage_14085A210* pStorage, void* pOther);   // 0x000000014085A210
struct Object_140818060;
Object_140818060* sub_0000000140818060();   // 0x0000000140818060

template <class T>
inline void Swap_14067F590(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14067F590
{
    AnyVtable_14067F590 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_14067F590()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_14067F590)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14067F590(Component_14082E020* pReference)
        : pfnVtable((AnyVtable_14067F590)&sub_000000014085A210), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14067F590 : BasicAny_14067F590
{
    void (*pVtable)();              // 0x18
    Descriptor_1406776E0* pNode;      // 0x20

    __forceinline MetaAny_14067F590() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14067F590(Component_14082E020* pReference)
        : BasicAny_14067F590(pReference), pVtable(&sub_0000000140063C80), pNode(reinterpret_cast<Descriptor_1406776E0*>(sub_0000000140818060()))
    {
    }
    __forceinline MetaAny_14067F590(MetaAny_14067F590&& other) : MetaAny_14067F590()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_14067F590(pVtable, other.pVtable);
        Swap_14067F590(pNode, other.pNode);
    }
    __forceinline MetaAny_14067F590& operator=(MetaAny_14067F590&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_14067F590(other.pVtable, pVtable);
        Swap_14067F590(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_14067F590()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067F590
{
    MetaAny_14067F590 tAny;

    __forceinline explicit MetaHandle_14067F590(Component_14082E020& tReference) { tAny = MetaAny_14067F590(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; };
struct Value_14067F590 { const void* pValue; };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

struct Registry_14082E020;
Component_14082E020* sub_000000014082E020(Registry_14082E020* pRegistry, unsigned int nEntity);   // 0x000000014082E020

// 0x000000014082DF20
Component_14082E020& sub_000000014082DF20(Registry_14082E020* pRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_14082E020& tComponent = *sub_000000014082E020(pRegistry, nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
