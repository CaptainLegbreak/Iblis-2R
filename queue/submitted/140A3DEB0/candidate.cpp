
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
struct IAllocator_140A3DEB0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};

struct Result_140A3DD30
{
    short nCode;
    int nDetail;
};

extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141768FD0[];   // 0x0000000141768FD0
extern const char g_0000000141768D30[];   // 0x0000000141768D30

struct Context_140A3DEB0
{
    char unk00[0x10];
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};

struct Factory_140A3DEB0;

// The common base: its vtable, then the context and two of the context's values.
struct Base_140A3DEB0
{
    Atomic<const void*> pVtbl;             // 0x00, volatile keeps the base vtable store
    Context_140A3DEB0* pContext;            // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18

    explicit Base_140A3DEB0(Context_140A3DEB0* pCtx)
    {
        pVtbl = g_00000001417320E0;
        pContext = pCtx;
        p10 = pCtx->p10;
        p18 = pCtx->p18;
    }
};

struct Interface_140A3DEB0
{
    const void* pVtbl;                      // 0x20
};

struct Table_140A3DEB0
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
    int n20;
    bool b24;

    Table_140A3DEB0() : p00(0), p08(0), p10(0), p18(0), n20(0), b24(false) {}
};

#pragma pack(push, 2)
struct Pair_140A3DEB0
{
    int nFirst;
    int nSecond;
    short nThird;
};
#pragma pack(pop)

struct Object_140A3DEB0 : Base_140A3DEB0, Interface_140A3DEB0
{
    void* p28;                              // 0x28
    Factory_140A3DEB0* pOwner;              // 0x30
    void* p38;                              // 0x38
    Table_140A3DEB0 tFirst;                 // 0x40
    Table_140A3DEB0 tSecond;                // 0x68
    void* p90;                              // 0x90
    void* p98;                              // 0x98
    int nA0;                                // 0xA0
    Pair_140A3DEB0 tA4;                     // 0xA4

    Object_140A3DEB0(Context_140A3DEB0* pCtx, Factory_140A3DEB0* pFactory)
        : Base_140A3DEB0(pCtx), pOwner(pFactory), p38(0), p90(0), p98(0), nA0(0), tA4()
    {
        Base_140A3DEB0::pVtbl = g_0000000141768FD0;
        Interface_140A3DEB0::pVtbl = g_0000000141768D30;
    }
};

struct Factory_140A3DEB0
{
    void* unk00;
    Context_140A3DEB0* pContext;            // 0x08
    IAllocator_140A3DEB0* pAllocator;       // 0x10

    Result_140A3DD30 Create(void* pUnused, Object_140A3DEB0** ppObject);
};

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

// Allocates and constructs an object on the factory's allocator and context, hands it back through ppObject and
// reports success.
// 0x0000000140A3DEB0
Result_140A3DD30 Factory_140A3DEB0::Create(void* pUnused, Object_140A3DEB0** ppObject)
{
    void* pMemory = pAllocator->Allocate(sizeof(Object_140A3DEB0), 8);
    Object_140A3DEB0* pObject = new (pMemory) Object_140A3DEB0(pContext, this);
    *ppObject = pObject;
    Result_140A3DD30 tResult;
    tResult.nCode = 0;
    tResult.nDetail = 0;
    return tResult;
}
