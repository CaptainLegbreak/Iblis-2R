
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        return tValue;
    }
    __forceinline T operator=(T t)
    {
        tValue = t;
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
struct IAllocator_1409CB1C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

struct Result_1409CB040
{
    short nCode;
    int nDetail;
};

extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_000000014167BD78[];   // 0x000000014167BD78
extern const char g_000000014167BB78[];   // 0x000000014167BB78

struct Context_1409CB1C0
{
    char unk00[0x10];
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

struct Factory_1409CB1C0;

// The common base: its vtable, then the context and two of the context's values.
struct Base_1409CB1C0
{
    Atomic<const void*> pVtbl;             // 0x00, volatile keeps the base vtable store
    Context_1409CB1C0* pContext;            // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18

    explicit Base_1409CB1C0(Context_1409CB1C0* pCtx)
    {
        pVtbl = g_0000000141645A60;
        pContext = pCtx;
        p10 = pCtx->p10;
        p18 = pCtx->p18;
    }
};

struct Interface_1409CB1C0
{
    const void* pVtbl;                      // 0x20
};

struct Table_1409CB1C0
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
    int n20;
    bool b24;

    Table_1409CB1C0() : p00(0), p08(0), p10(0), p18(0), n20(0), b24(false) {}
};

#pragma pack(push, 2)
struct Pair_1409CB1C0
{
    int nFirst;
    int nSecond;
    short nThird;
};
#pragma pack(pop)

struct Object_1409CB1C0 : Base_1409CB1C0, Interface_1409CB1C0
{
    void* p28;                              // 0x28
    Factory_1409CB1C0* pOwner;              // 0x30
    void* p38;                              // 0x38
    Table_1409CB1C0 tFirst;                 // 0x40
    Table_1409CB1C0 tSecond;                // 0x68
    void* p90;                              // 0x90
    void* p98;                              // 0x98
    int nA0;                                // 0xA0
    Pair_1409CB1C0 tA4;                     // 0xA4

    Object_1409CB1C0(Context_1409CB1C0* pCtx, Factory_1409CB1C0* pFactory)
        : Base_1409CB1C0(pCtx), pOwner(pFactory), p38(0), p90(0), p98(0), nA0(0), tA4()
    {
        Base_1409CB1C0::pVtbl = g_000000014167BD78;
        Interface_1409CB1C0::pVtbl = g_000000014167BB78;
    }
};

struct Factory_1409CB1C0
{
    void* unk00;
    Context_1409CB1C0* pContext;            // 0x08
    IAllocator_1409CB1C0* pAllocator;       // 0x10

    Result_1409CB040 Create(void* pUnused, Object_1409CB1C0** ppObject);
};

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

// Allocates and constructs an object on the factory's allocator and context, hands it back through ppObject and
// reports success.
// 0x00000001409CB1C0
Result_1409CB040 Factory_1409CB1C0::Create(void* pUnused, Object_1409CB1C0** ppObject)
{
    void* pMemory = pAllocator->Allocate(sizeof(Object_1409CB1C0), 8);
    Object_1409CB1C0* pObject = new (pMemory) Object_1409CB1C0(pContext, this);
    *ppObject = pObject;
    Result_1409CB040 tResult;
    tResult.nCode = 0;
    tResult.nDetail = 0;
    return tResult;
}
