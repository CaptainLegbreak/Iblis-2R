// 0x000000014069C6C0  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Registry_14069E3C0;
struct Component_14069E3C0
{
    char unk0x00[0x70];
    float fMin;                             // 0x70
    float fMax;                             // 0x74
};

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
struct Storage_1406A1310;
void* sub_00000001406A1310(int nOp, Storage_1406A1310* pStorage, void* pOther);   // 0x00000001406A1310
struct Object_140677080;
Object_140677080* sub_0000000140677080();   // 0x0000000140677080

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
    __forceinline explicit BasicAny_14067F590(Component_14069E3C0* pReference)
        : pfnVtable((AnyVtable_14067F590)&sub_00000001406A1310), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14067F590 : BasicAny_14067F590
{
    void (*pVtable)();              // 0x18
    Descriptor_1406776E0* pNode;      // 0x20

    __forceinline MetaAny_14067F590() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_14067F590(Component_14069E3C0* pReference)
        : BasicAny_14067F590(pReference), pVtable(&sub_0000000140063C80), pNode(reinterpret_cast<Descriptor_1406776E0*>(sub_0000000140677080()))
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

    __forceinline explicit MetaHandle_14067F590(Component_14069E3C0& tReference) { tAny = MetaAny_14067F590(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_14067F590 { void* pReader; };
struct Value_14067F590 { const void* pValue; };
void sub_0000000140675930(MetaHandle_14067F590 tInstance, Reader_14067F590 tReader, const Value_14067F590& tValue);   // 0x0000000140675930
// iblis: differs the last parameter is a class with a copy constructor there, so it travels as a pointer too; the handle and the type are one physical slot each

struct Registry_14069E3C0;
Component_14069E3C0* sub_000000014069E3C0(Registry_14069E3C0* pRegistry, unsigned int nEntity);   // 0x000000014069E3C0

// 0x000000014069C6C0
void sub_000000014069C6C0(Registry_14069E3C0* pRegistry, unsigned int nEntity, Reader_14067F590 tReader, const Value_14067F590& tValue)
{
    const void* pValue = tValue.pValue;
    Component_14069E3C0& tComponent = *sub_000000014069E3C0(pRegistry, nEntity);
    sub_0000000140675930(MetaHandle_14067F590(tComponent), tReader, Value_14067F590{ pValue });
    float fMin = tComponent.fMin < tComponent.fMax ? tComponent.fMin : tComponent.fMax;
    float fMax = tComponent.fMin > tComponent.fMax ? tComponent.fMin : tComponent.fMax;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (tValue.pValue) pNone = 0; else pNone = (void*)(tValue.pValue); if (pNone) { _ReadWriteBarrier(); } }

    tComponent.fMin = fMin;
    tComponent.fMax = fMax;
}
