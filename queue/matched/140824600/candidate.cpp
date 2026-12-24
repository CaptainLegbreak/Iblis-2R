// 0x0000000140824600  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
// iblis: std:c++17
struct Registry_140824600;
struct Component_140824600;

int sub_0000000140078600();   // 0x0000000140078600
void sub_0000000140063C80();   // 0x0000000140063C80
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_140824600;
struct Descriptor_140818C00
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140824600
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140824600)(int nOp, const MetaAny_140824600* pAny, void* pOther);
struct Storage_140858E00;
void* sub_0000000140858E00(int nOp, Storage_140858E00* pStorage, void* pOther);   // 0x0000000140858E00
Descriptor_140818C00* sub_0000000140818C00();   // 0x0000000140818C00

template <class T>
inline void Swap_140824600(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140824600
{
    AnyVtable_140824600 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140824600()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140824600)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140824600(Component_140824600* pReference)
        : pfnVtable((AnyVtable_140824600)&sub_0000000140858E00), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140824600 : BasicAny_140824600
{
    void (*pVtable)();              // 0x18
    Descriptor_140818C00* pNode;      // 0x20

    __forceinline MetaAny_140824600() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140824600(Component_140824600* pReference)
        : BasicAny_140824600(pReference), pVtable(&sub_0000000140063C80), pNode(sub_0000000140818C00())
    {
    }
    __forceinline MetaAny_140824600(MetaAny_140824600&& other) : MetaAny_140824600()
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_140824600(pVtable, other.pVtable);
        Swap_140824600(pNode, other.pNode);
    }
    __forceinline MetaAny_140824600& operator=(MetaAny_140824600&& other)
    {
        sub_0000000140170700((Callable_140170700*)&other, (Callable_140170700*)this);
        Swap_140824600(other.pVtable, pVtable);
        Swap_140824600(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140824600()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_140824600
{
    MetaAny_140824600 tAny;

    __forceinline explicit MetaHandle_140824600(Component_140824600& tReference) { tAny = MetaAny_140824600(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_140824600 { void* pReader; };
struct Value_140824600 { const void* pValue; };
void sub_0000000140675930(MetaHandle_140824600 tInstance, Reader_140824600 tReader, const Value_140824600& tValue);   // 0x0000000140675930

struct Pool_140824710
{
    Component_140824600& Emplace(Registry_140824600& tRegistry, unsigned int nEntity);   // 0x0000000140824710
};
struct Registry_140824600
{
    Pool_140824710& Assure();   // 0x0000000140848630
    Component_140824600& Emplace(unsigned int nEntity) { return Assure().Emplace(*this, nEntity); }
};

// 0x0000000140824600
Component_140824600& sub_0000000140824600(Registry_140824600& tRegistry, unsigned int nEntity, Reader_140824600 tReader, const Value_140824600& tValue)
{
    Component_140824600& tComponent = tRegistry.Emplace(nEntity);
    sub_0000000140675930(MetaHandle_140824600(tComponent), tReader, Value_140824600(tValue));
    return tComponent;
}
