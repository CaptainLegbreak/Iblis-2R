// 0x0000000140895A00  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
// iblis: std:c++17
struct Registry_140895A00;
struct Component_140895A00;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_140895A00;
struct Descriptor_140889FA0
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140895A00
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_140895A00)(int nOp, const MetaAny_140895A00* pAny, void* pOther);
struct Storage_1408CA300;
void* sub_00000001408CA300(int nOp, Storage_1408CA300* pStorage, void* pOther);   // 0x00000001408CA300
Descriptor_140889FA0* sub_0000000140889FA0();   // 0x0000000140889FA0

template <class T>
inline void Swap_140895A00(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_140895A00
{
    AnyVtable_140895A00 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_140895A00()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_140895A00)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_140895A00(Component_140895A00* pReference)
        : pfnVtable((AnyVtable_140895A00)&sub_00000001408CA300), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140895A00 : BasicAny_140895A00
{
    void (*pVtable)();              // 0x18
    Descriptor_140889FA0* pNode;      // 0x20

    __forceinline MetaAny_140895A00() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_140895A00(Component_140895A00* pReference)
        : BasicAny_140895A00(pReference), pVtable(&sub_000000014005F410), pNode(sub_0000000140889FA0())
    {
    }
    __forceinline MetaAny_140895A00(MetaAny_140895A00&& other) : MetaAny_140895A00()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_140895A00(pVtable, other.pVtable);
        Swap_140895A00(pNode, other.pNode);
    }
    __forceinline MetaAny_140895A00& operator=(MetaAny_140895A00&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_140895A00(other.pVtable, pVtable);
        Swap_140895A00(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_140895A00()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_140895A00
{
    MetaAny_140895A00 tAny;

    __forceinline explicit MetaHandle_140895A00(Component_140895A00& tReference) { tAny = MetaAny_140895A00(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_140895A00 { void* pReader; };
struct Value_140895A00 { const void* pValue; };
void sub_00000001406E5560(MetaHandle_140895A00 tInstance, Reader_140895A00 tReader, const Value_140895A00& tValue);   // 0x00000001406E5560

struct Pool_140895B10
{
    Component_140895A00& Emplace(Registry_140895A00& tRegistry, unsigned int nEntity);   // 0x0000000140895B10
};
struct Registry_140895A00
{
    Pool_140895B10& Assure();   // 0x00000001408B9B30
    Component_140895A00& Emplace(unsigned int nEntity) { return Assure().Emplace(*this, nEntity); }
};

// 0x0000000140895A00
Component_140895A00& sub_0000000140895A00(Registry_140895A00& tRegistry, unsigned int nEntity, Reader_140895A00 tReader, const Value_140895A00& tValue)
{
    Component_140895A00& tComponent = tRegistry.Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_140895A00(tComponent), tReader, Value_140895A00(tValue));
    return tComponent;
}
