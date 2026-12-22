// 0x000000014088EE30  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
// iblis: std:c++17
struct Registry_14088EE30;
struct Component_14088EE30;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_14088EE30;
struct TypeDesc_14088A4E0
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_14088EE30
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_14088EE30)(int nOp, const MetaAny_14088EE30* pAny, void* pOther);
struct Storage_1408C99E0;
void* sub_00000001408C99E0(int nOp, Storage_1408C99E0* pStorage, void* pOther);   // 0x00000001408C99E0
const TypeDesc_14088A4E0* sub_000000014088A4E0();   // 0x000000014088A4E0

template <class T>
inline void Swap_14088EE30(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14088EE30
{
    AnyVtable_14088EE30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_14088EE30()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_14088EE30)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14088EE30(Component_14088EE30* pReference)
        : pfnVtable((AnyVtable_14088EE30)&sub_00000001408C99E0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14088EE30 : BasicAny_14088EE30
{
    void (*pVtable)();              // 0x18
    const TypeDesc_14088A4E0* pNode;      // 0x20

    __forceinline MetaAny_14088EE30() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14088EE30(Component_14088EE30* pReference)
        : BasicAny_14088EE30(pReference), pVtable(&sub_000000014005F410), pNode(sub_000000014088A4E0())
    {
    }
    __forceinline MetaAny_14088EE30(MetaAny_14088EE30&& other) : MetaAny_14088EE30()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_14088EE30(pVtable, other.pVtable);
        Swap_14088EE30(pNode, other.pNode);
    }
    __forceinline MetaAny_14088EE30& operator=(MetaAny_14088EE30&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_14088EE30(other.pVtable, pVtable);
        Swap_14088EE30(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_14088EE30()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14088EE30
{
    MetaAny_14088EE30 tAny;

    __forceinline explicit MetaHandle_14088EE30(Component_14088EE30& tReference) { tAny = MetaAny_14088EE30(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14088EE30 { void* pReader; };
struct Value_14088EE30 { const void* pValue; };
void sub_00000001406E5560(MetaHandle_14088EE30 tInstance, Reader_14088EE30 tReader, const Value_14088EE30& tValue);   // 0x00000001406E5560

struct Pool_14088EF40
{
    Component_14088EE30& Emplace(Registry_14088EE30& tRegistry, unsigned int nEntity);   // 0x000000014088EF40
};
struct Registry_14088EE30
{
    Pool_14088EF40& Assure();   // 0x00000001408B8F50
    Component_14088EE30& Emplace(unsigned int nEntity) { return Assure().Emplace(*this, nEntity); }
};

// 0x000000014088EE30
Component_14088EE30& sub_000000014088EE30(Registry_14088EE30& tRegistry, unsigned int nEntity, Reader_14088EE30 tReader, const Value_14088EE30& tValue)
{
    Component_14088EE30& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_14088EE30(tComponent), tReader, Value_14088EE30(tValue));
    return tComponent;
}
