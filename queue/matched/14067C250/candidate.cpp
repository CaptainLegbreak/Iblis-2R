// Ported by tools/clone_port.py from the verified 0x000000014082DF20 (sub_000000014082DF20): the same code once relocations are masked.
// 0x000000014082DF20  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
// iblis: std:c++17
struct Registry_14067C350;
struct Component_14067C350;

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
struct Storage_14068FA70;
void* sub_000000014068FA70(int nOp, Storage_14068FA70* pStorage, void* pOther);   // 0x000000014068FA70
struct Object_140677C30;
Object_140677C30* sub_0000000140677C30();   // 0x0000000140677C30
// iblis: differs this unit's own view of the types; same registers and sizes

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
    __forceinline explicit BasicAny_14067F590(Component_14067C350* pReference)
        : pfnVtable((AnyVtable_14067F590)&sub_000000014068FA70), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14067F590 : BasicAny_14067F590
{
    void (*pVtable)();              // 0x18
    Descriptor_1406776E0* pNode;      // 0x20

    __forceinline MetaAny_14067F590() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14067F590(Component_14067C350* pReference)
        : BasicAny_14067F590(pReference), pVtable(&sub_0000000140063C80), pNode(reinterpret_cast<Descriptor_1406776E0*>(sub_0000000140677C30()))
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

    __forceinline explicit MetaHandle_14067F590(Component_14067C350& tReference) { tAny = MetaAny_14067F590(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; };
struct Value_14067F590 { const void* pValue; };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930

struct Registry_14067C350;
struct Registry_140687330
{
    Component_14067C350* Emplace(unsigned int nEntity);   // 0x000000014067C350
};

// 0x000000014067C250
Component_14067C350& sub_000000014067C250(Registry_14067C350* pRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    Component_14067C350& tComponent = *((Registry_140687330*)pRegistry)->Emplace(nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590(tValue));
    return tComponent;
}
