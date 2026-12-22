extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct FunctionStorage;
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only
// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual void* GetCallable() = 0;
};
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern char g_00000001417E23E8[];    // 0x00000001417E23E8
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Message_0000000141175800
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                               // 0x18
    int f_1C;                               // 0x1C

    __forceinline Message_0000000141175800(const Message_0000000141175800& from) : pVtbl(g_00000001417CBD98), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct Message_000000014122DD80
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x14
    // Volatile stands in for the real type, which is unknown: it is what keeps
    // the vtable store ahead of the call's arguments.
    void* volatile f_18;                    // 0x18

    __forceinline Message_000000014122DD80(const Message_000000014122DD80& from) : pVtbl((void**)g_00000001417E23E8), internal_metadata(nullptr)
    {
        has_bits[0] = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        MergeFrom(from);
    }
    void MergeFrom(const Message_000000014122DD80& from);   // 0x000000014122DD80
};

struct Function_1410F9C50
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    __forceinline Function_1410F9C50(const Function_1410F9C50& other) : nValue(1) { sub_000000014008F8C0(&nValue, &other.nValue); }
};

struct Bound_1410F9C50
{
    Message_0000000141175800 tFirst;        // 0x00
    Message_000000014122DD80 tSecond;       // 0x20
    Function_1410F9C50 tFunction;           // 0x40

    __forceinline Bound_1410F9C50(const Bound_1410F9C50& o) : tFirst(o.tFirst), tSecond(o.tSecond), tFunction(o.tFunction) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_1410F9C50 : FunctionImplBase
{
    Bound_1410F9C50 tBound;                 // 0x08

    __forceinline Holder_1410F9C50(const Bound_1410F9C50& t) : tBound(t) {}
};

struct Impl_1410F9C50 : Holder_1410F9C50
{
    Impl_1410F9C50(const Bound_1410F9C50& t);
    void* Destroy(unsigned int nFlags) override;   // 0x00000001410F9E80
    void Invoke() override;                 // 0x00000001410F9910
    void GetTypeInfo() override;            // 0x0000000140C6D2C0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410F9A10
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410F9A20
    void* GetCallable() override;           // 0x000000014005F300
};

// Constructor: copies the two messages and the function to call.
// 0x00000001410F9C50
Impl_1410F9C50::Impl_1410F9C50(const Bound_1410F9C50& t) : Holder_1410F9C50(t)
{
}

