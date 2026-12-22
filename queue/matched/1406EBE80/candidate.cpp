// Ported by tools/clone_port.py from the verified 0x000000014089F320 (sub_000000014089F320): the same code once relocations are masked.
// 0x000000014089F320  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
// iblis: std:c++17
struct Registry_1406EBF80;
struct Component_1406EBF80;

int sub_0000000140087430();   // 0x0000000140087430
void sub_000000014005F410();   // 0x000000014005F410
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_1406EF1C0;
struct Descriptor_1406E7310
{
    char pad00[0x90];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1406EF1C0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};
typedef void* (*AnyVtable_1406EF1C0)(int nOp, const MetaAny_1406EF1C0* pAny, void* pOther);
struct Storage_1406FF6A0;
void* sub_00000001406FF6A0(int nOp, Storage_1406FF6A0* pStorage, void* pOther);   // 0x00000001406FF6A0
struct Object_1406E7860;
Object_1406E7860* sub_00000001406E7860();   // 0x00000001406E7860
// iblis: differs this unit's own view of the types; same registers and sizes

template <class T>
inline void Swap_1406EF1C0(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1406EF1C0
{
    AnyVtable_1406EF1C0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    unsigned long long nStorage10;  // 0x10

    __forceinline BasicAny_1406EF1C0()
    {
        nStorage10 = 0;
        pfnVtable = (AnyVtable_1406EF1C0)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1406EF1C0(Component_1406EBF80* pReference)
        : pfnVtable((AnyVtable_1406EF1C0)&sub_00000001406FF6A0), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1406EF1C0 : BasicAny_1406EF1C0
{
    void (*pVtable)();              // 0x18
    Descriptor_1406E7310* pNode;      // 0x20

    __forceinline MetaAny_1406EF1C0() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_1406EF1C0(Component_1406EBF80* pReference)
        : BasicAny_1406EF1C0(pReference), pVtable(&sub_000000014005F410), pNode(reinterpret_cast<Descriptor_1406E7310*>(sub_00000001406E7860()))
    {
    }
    __forceinline MetaAny_1406EF1C0(MetaAny_1406EF1C0&& other) : MetaAny_1406EF1C0()
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_1406EF1C0(pVtable, other.pVtable);
        Swap_1406EF1C0(pNode, other.pNode);
    }
    __forceinline MetaAny_1406EF1C0& operator=(MetaAny_1406EF1C0&& other)
    {
        sub_00000001401AE050((Callable_1401AE050*)&other, (Callable_1401AE050*)this);
        Swap_1406EF1C0(other.pVtable, pVtable);
        Swap_1406EF1C0(other.pNode, pNode);
        return *this;
    }
    __forceinline ~MetaAny_1406EF1C0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF1C0
{
    MetaAny_1406EF1C0 tAny;

    __forceinline explicit MetaHandle_1406EF1C0(Component_1406EBF80& tReference) { tAny = MetaAny_1406EF1C0(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; };
struct Value_1406EF1C0 { const void* pValue; };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560

struct Registry_1406EBF80;
struct Registry_1406F6F60
{
    Component_1406EBF80* Emplace(unsigned int nEntity);   // 0x00000001406EBF80
};

// 0x00000001406EBE80
Component_1406EBF80& sub_00000001406EBE80(Registry_1406EBF80* pRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    Component_1406EBF80& tComponent = *((Registry_1406F6F60*)pRegistry)->Emplace(nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0(tValue));
    return tComponent;
}
