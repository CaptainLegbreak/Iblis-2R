// 0x000000014070C390  reads one component from the data file: adds it to the entity, then loads its fields through EnTT meta
// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Registry_14070E0C0;
struct Component_14070E0C0
{
    char unk0x00[0x70];
    float fMin;                             // 0x70
    float fMax;                             // 0x74
};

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
struct Storage_140711010;
void* sub_0000000140711010(int nOp, Storage_140711010* pStorage, void* pOther);   // 0x0000000140711010
struct Object_1406E6CB0;
Object_1406E6CB0* sub_00000001406E6CB0();   // 0x00000001406E6CB0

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
    __forceinline explicit BasicAny_1406EF1C0(Component_14070E0C0* pReference)
        : pfnVtable((AnyVtable_1406EF1C0)&sub_0000000140711010), pStorage08(pReference)
    {
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1406EF1C0 : BasicAny_1406EF1C0
{
    void (*pVtable)();              // 0x18
    Descriptor_1406E7310* pNode;      // 0x20

    __forceinline MetaAny_1406EF1C0() : pVtable(nullptr), pNode(nullptr) {}
    __forceinline explicit MetaAny_1406EF1C0(Component_14070E0C0* pReference)
        : BasicAny_1406EF1C0(pReference), pVtable(&sub_000000014005F410), pNode(reinterpret_cast<Descriptor_1406E7310*>(sub_00000001406E6CB0()))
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

    __forceinline explicit MetaHandle_1406EF1C0(Component_14070E0C0& tReference) { tAny = MetaAny_1406EF1C0(&tReference); }
};

// a one-pointer handle, passed by value
struct Reader_1406EF1C0 { void* pReader; };
struct Value_1406EF1C0 { const void* pValue; };
void sub_00000001406E5560(MetaHandle_1406EF1C0 tInstance, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue);   // 0x00000001406E5560
// iblis: differs the last parameter is a class with a copy constructor there, so it travels as a pointer too; the handle and the type are one physical slot each

struct Registry_14070E0C0;
Component_14070E0C0* sub_000000014070E0C0(Registry_14070E0C0* pRegistry, unsigned int nEntity);   // 0x000000014070E0C0

// 0x000000014070C390
void sub_000000014070C390(Registry_14070E0C0* pRegistry, unsigned int nEntity, Reader_1406EF1C0 tReader, const Value_1406EF1C0& tValue)
{
    const void* pValue = tValue.pValue;
    Component_14070E0C0& tComponent = *sub_000000014070E0C0(pRegistry, nEntity);
    sub_00000001406E5560(MetaHandle_1406EF1C0(tComponent), tReader, Value_1406EF1C0{ pValue });
    float fMin = tComponent.fMin < tComponent.fMax ? tComponent.fMin : tComponent.fMax;
    float fMax = tComponent.fMin > tComponent.fMax ? tComponent.fMin : tComponent.fMax;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (tValue.pValue) pNone = 0; else pNone = (void*)(tValue.pValue); if (pNone) { _ReadWriteBarrier(); } }

    tComponent.fMin = fMin;
    tComponent.fMax = fMax;
}
